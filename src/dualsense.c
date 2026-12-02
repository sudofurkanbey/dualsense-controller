#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <wchar.h>

#include <hidapi/hidapi.h>

#include "dsx/dualsense.h"
#include "dsx/crc32.h"
#include "dsx/protocol.h"

struct dsx_device {
    hid_device *handle;
    char path[256];
    char serial[32];
    uint16_t vendor_id;
    uint16_t product_id;
    dsx_connection_type_t connection_type;
    uint8_t output_seq; /* 0-15 sequence counter for BT */

    /* Staged output buffer */
    struct dsx_raw_output_common staged;
};

int dsx_init(void)
{
    return hid_init();
}

void dsx_cleanup(void)
{
    hid_exit();
}

static dsx_connection_type_t detect_connection_type(const struct hid_device_info *info)
{
    if (!info) return DSX_CONN_UNKNOWN;

    /* In hidapi: on Linux, Bluetooth devices typically report interface_number == -1 */
    if (info->interface_number == -1) {
        return DSX_CONN_BLUETOOTH;
    }

    if (info->path) {
        if (strstr(info->path, "bluetooth") || strstr(info->path, "0005:") || strstr(info->path, "BLUETOOTH")) {
            return DSX_CONN_BLUETOOTH;
        }
    }

    return DSX_CONN_USB;
}

dsx_device_info_t* dsx_enumerate(void)
{
    struct hid_device_info *devs = hid_enumerate(DSX_VENDOR_ID, 0x0);
    dsx_device_info_t *head = NULL;
    dsx_device_info_t **tail = &head;

    for (struct hid_device_info *cur = devs; cur != NULL; cur = cur->next) {
        if (cur->product_id != DSX_PRODUCT_ID && cur->product_id != DSX_EDGE_PRODUCT_ID) {
            continue;
        }

        dsx_device_info_t *item = (dsx_device_info_t*)calloc(1, sizeof(dsx_device_info_t));
        if (!item) continue;

        if (cur->path) {
            strncpy(item->path, cur->path, sizeof(item->path) - 1);
        }
        if (cur->serial_number) {
            if (wcstombs(item->serial, cur->serial_number, sizeof(item->serial) - 1) == (size_t)-1) {
                item->serial[0] = '\0';
            }
        }
        item->vendor_id = cur->vendor_id;
        item->product_id = cur->product_id;
        item->connection_type = detect_connection_type(cur);

        *tail = item;
        tail = &item->next;
    }

    hid_free_enumeration(devs);
    return head;
}

void dsx_free_enumeration(dsx_device_info_t *list)
{
    while (list) {
        dsx_device_info_t *next = list->next;
        free(list);
        list = next;
    }
}

static dsx_device_t* dsx_create_handle(hid_device *handle, const char *path, const char *serial,
                                      uint16_t vid, uint16_t pid, dsx_connection_type_t conn)
{
    dsx_device_t *dev = (dsx_device_t*)calloc(1, sizeof(dsx_device_t));
    if (!dev) {
        hid_close(handle);
        return NULL;
    }

    dev->handle = handle;
    if (path) snprintf(dev->path, sizeof(dev->path), "%s", path);
    if (serial) snprintf(dev->serial, sizeof(dev->serial), "%s", serial);
    dev->vendor_id = vid;
    dev->product_id = pid;
    dev->connection_type = conn;
    dev->output_seq = 0;

    /* Initialize default staged output flags */
    dev->staged.valid_flag0 = DSX_FLAG0_COMPATIBLE_VIBRATION | DSX_FLAG0_HAPTICS_SELECT;
    dev->staged.valid_flag1 = DSX_FLAG1_LIGHTBAR | DSX_FLAG1_PLAYER_INDICATOR | DSX_FLAG1_MIC_MUTE_LED;
    dev->staged.valid_flag2 = DSX_FLAG2_LIGHTBAR_SETUP | DSX_FLAG2_LED_BRIGHTNESS;
    dev->staged.lightbar_setup = DSX_LIGHTBAR_SETUP_LIGHT_ON;

    return dev;
}

dsx_device_t* dsx_open(const char *serial_or_path)
{
    dsx_device_info_t *list = dsx_enumerate();
    dsx_device_info_t *target = NULL;

    for (dsx_device_info_t *cur = list; cur != NULL; cur = cur->next) {
        if (!serial_or_path ||
            strcmp(cur->serial, serial_or_path) == 0 ||
            strcmp(cur->path, serial_or_path) == 0) {
            target = cur;
            break;
        }
    }

    if (!target) {
        dsx_free_enumeration(list);
        return NULL;
    }

    hid_device *h = hid_open_path(target->path);
    if (!h) {
        dsx_free_enumeration(list);
        return NULL;
    }

    dsx_device_t *dev = dsx_create_handle(h, target->path, target->serial,
                                         target->vendor_id, target->product_id,
                                         target->connection_type);
    dsx_free_enumeration(list);
    return dev;
}

dsx_device_t* dsx_open_first(void)
{
    return dsx_open(NULL);
}

void dsx_close(dsx_device_t *dev)
{
    if (!dev) return;
    if (dev->handle) {
        hid_close(dev->handle);
        dev->handle = NULL;
    }
    free(dev);
}

dsx_connection_type_t dsx_get_connection_type(const dsx_device_t *dev)
{
    return dev ? dev->connection_type : DSX_CONN_UNKNOWN;
}

const char* dsx_get_serial(const dsx_device_t *dev)
{
    return dev ? dev->serial : "";
}

uint16_t dsx_get_product_id(const dsx_device_t *dev)
{
    return dev ? dev->product_id : 0;
}

bool dsx_is_edge(const dsx_device_t *dev)
{
    return dev ? (dev->product_id == DSX_EDGE_PRODUCT_ID) : false;
}

/* Helpers for trigger bitpacking */
static void pack_trigger_zones(uint8_t mode, const uint8_t strength[10], uint8_t frequency,
                               uint8_t *out_mode, uint8_t out_param[10])
{
    *out_mode = mode;
    memset(out_param, 0, 10);

    uint32_t strength_zones = 0;
    uint16_t active_zones = 0;

    for (int i = 0; i < 10; i++) {
        uint8_t s = strength[i] > 8 ? 8 : strength[i];
        if (s > 0) {
            uint8_t s_val = (uint8_t)((s - 1) & 0x07);
            strength_zones |= (uint32_t)(s_val << (3 * i));
            active_zones |= (uint16_t)(1 << i);
        }
    }

    out_param[0] = (uint8_t)(active_zones & 0xFF);
    out_param[1] = (uint8_t)((active_zones >> 8) & 0xFF);
    out_param[2] = (uint8_t)(strength_zones & 0xFF);
    out_param[3] = (uint8_t)((strength_zones >> 8) & 0xFF);
    out_param[4] = (uint8_t)((strength_zones >> 16) & 0xFF);
    out_param[5] = (uint8_t)((strength_zones >> 24) & 0xFF);
    out_param[8] = frequency;
}

void dsx_trigger_set_off(dsx_device_t *dev, dsx_trigger_side_t side)
{
    if (!dev) return;
    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = DSX_TRIGGER_EFFECT_OFF;
        memset(dev->staged.left_trigger_param, 0, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = DSX_TRIGGER_EFFECT_OFF;
        memset(dev->staged.right_trigger_param, 0, 10);
    }
}

void dsx_trigger_set_feedback(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t position, uint8_t strength)
{
    if (!dev) return;
    if (position > 9) position = 9;
    if (strength > 8) strength = 8;
    if (strength == 0) strength = 1;

    uint8_t strength_array[10] = {0};
    for (int i = position; i < 10; i++) {
        strength_array[i] = strength;
    }

    uint8_t mode = 0;
    uint8_t params[10] = {0};
    pack_trigger_zones(DSX_TRIGGER_EFFECT_FEEDBACK, strength_array, 0, &mode, params);

    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = mode;
        memcpy(dev->staged.left_trigger_param, params, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = mode;
        memcpy(dev->staged.right_trigger_param, params, 10);
    }
}

void dsx_trigger_set_weapon(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t start_pos, uint8_t end_pos, uint8_t strength)
{
    if (!dev) return;
    if (start_pos > 7) start_pos = 7;
    if (start_pos < 2) start_pos = 2;
    if (end_pos > 8) end_pos = 8;
    if (end_pos <= start_pos) end_pos = start_pos + 1;
    if (strength > 8) strength = 8;
    if (strength == 0) strength = 1;

    uint16_t zones = (uint16_t)((1 << start_pos) | (1 << end_pos));
    uint8_t params[10] = {0};
    params[0] = (uint8_t)(zones & 0xFF);
    params[1] = (uint8_t)((zones >> 8) & 0xFF);
    params[2] = strength - 1;

    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = DSX_TRIGGER_EFFECT_WEAPON;
        memcpy(dev->staged.left_trigger_param, params, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = DSX_TRIGGER_EFFECT_WEAPON;
        memcpy(dev->staged.right_trigger_param, params, 10);
    }
}

void dsx_trigger_set_bow(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t start_pos, uint8_t end_pos, uint8_t pull_strength, uint8_t snap_force)
{
    if (!dev) return;
    if (start_pos > 8) start_pos = 8;
    if (end_pos > 8) end_pos = 8;
    if (end_pos <= start_pos) end_pos = start_pos + 1;
    if (pull_strength > 8) pull_strength = 8;
    if (pull_strength == 0) pull_strength = 1;
    if (snap_force > 8) snap_force = 8;
    if (snap_force == 0) snap_force = 1;

    uint16_t zones = (uint16_t)((1 << start_pos) | (1 << end_pos));
    uint32_t force_pair = (uint32_t)(((pull_strength - 1) & 0x07) | (((snap_force - 1) & 0x07) << 3));

    uint8_t params[10] = {0};
    params[0] = (uint8_t)(zones & 0xFF);
    params[1] = (uint8_t)((zones >> 8) & 0xFF);
    params[2] = (uint8_t)(force_pair & 0xFF);

    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = DSX_TRIGGER_EFFECT_BOW;
        memcpy(dev->staged.left_trigger_param, params, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = DSX_TRIGGER_EFFECT_BOW;
        memcpy(dev->staged.right_trigger_param, params, 10);
    }
}

void dsx_trigger_set_machine(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t start_pos, uint8_t end_pos, uint8_t strength, uint8_t frequency)
{
    if (!dev) return;
    if (start_pos > 8) start_pos = 8;
    if (start_pos == 0) start_pos = 1;
    if (end_pos > 9) end_pos = 9;
    if (end_pos <= start_pos) end_pos = start_pos + 1;
    if (strength > 7) strength = 7;
    if (frequency == 0) frequency = 1;

    uint16_t zones = (uint16_t)((1 << start_pos) | (1 << end_pos));
    uint32_t force_pair = (uint32_t)(((strength & 0x07) << 0) | (0 << 3));

    uint8_t params[10] = {0};
    params[0] = (uint8_t)(zones & 0xFF);
    params[1] = (uint8_t)((zones >> 8) & 0xFF);
    params[2] = (uint8_t)(force_pair & 0xFF);
    params[3] = frequency;
    params[4] = 10; /* period in tenths of a second (1.0s) */

    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = DSX_TRIGGER_EFFECT_MACHINE;
        memcpy(dev->staged.left_trigger_param, params, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = DSX_TRIGGER_EFFECT_MACHINE;
        memcpy(dev->staged.right_trigger_param, params, 10);
    }
}

void dsx_trigger_set_vibration(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t position, uint8_t amplitude, uint8_t frequency)
{
    if (!dev) return;
    if (position > 9) position = 9;
    if (amplitude > 8) amplitude = 8;
    if (amplitude == 0) amplitude = 1;
    if (frequency == 0) frequency = 1;

    uint8_t strength_array[10] = {0};
    for (int i = position; i < 10; i++) {
        strength_array[i] = amplitude;
    }

    uint8_t mode = 0;
    uint8_t params[10] = {0};
    pack_trigger_zones(DSX_TRIGGER_EFFECT_VIBRATION, strength_array, frequency, &mode, params);

    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = mode;
        memcpy(dev->staged.left_trigger_param, params, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = mode;
        memcpy(dev->staged.right_trigger_param, params, 10);
    }
}

void dsx_trigger_set_raw(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t mode, const uint8_t params[10])
{
    if (!dev || !params) return;
    if (side == DSX_TRIGGER_LEFT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_LEFT_TRIGGER;
        dev->staged.left_trigger_motor_mode = mode;
        memcpy(dev->staged.left_trigger_param, params, 10);
    }
    if (side == DSX_TRIGGER_RIGHT || side == DSX_TRIGGER_BOTH) {
        dev->staged.valid_flag0 |= DSX_FLAG0_RIGHT_TRIGGER;
        dev->staged.right_trigger_motor_mode = mode;
        memcpy(dev->staged.right_trigger_param, params, 10);
    }
}

void dsx_set_lightbar(dsx_device_t *dev, uint8_t r, uint8_t g, uint8_t b)
{
    if (!dev) return;
    dev->staged.valid_flag1 |= DSX_FLAG1_LIGHTBAR;
    dev->staged.valid_flag2 |= DSX_FLAG2_LIGHTBAR_SETUP;
    dev->staged.lightbar_setup = DSX_LIGHTBAR_SETUP_LIGHT_ON;
    dev->staged.lightbar_red = r;
    dev->staged.lightbar_green = g;
    dev->staged.lightbar_blue = b;
}

void dsx_set_led_brightness(dsx_device_t *dev, uint8_t brightness_level)
{
    if (!dev) return;
    if (brightness_level > 2) brightness_level = 0;
    dev->staged.valid_flag2 |= DSX_FLAG2_LED_BRIGHTNESS;
    dev->staged.led_brightness = brightness_level;
}

void dsx_set_player_leds(dsx_device_t *dev, uint8_t player_mask)
{
    if (!dev) return;
    dev->staged.valid_flag1 |= DSX_FLAG1_PLAYER_INDICATOR;
    dev->staged.player_leds = player_mask;
}

void dsx_set_mic_led(dsx_device_t *dev, dsx_mic_led_t mode)
{
    if (!dev) return;
    dev->staged.valid_flag1 |= DSX_FLAG1_MIC_MUTE_LED;
    dev->staged.mute_button_led = (uint8_t)mode;
}

void dsx_set_rumble(dsx_device_t *dev, uint8_t heavy_motor, uint8_t light_motor)
{
    if (!dev) return;
    dev->staged.valid_flag0 |= DSX_FLAG0_COMPATIBLE_VIBRATION;
    dev->staged.motor_left = heavy_motor;
    dev->staged.motor_right = light_motor;
}

int dsx_send_report(dsx_device_t *dev)
{
    if (!dev || !dev->handle) return -1;

    if (dev->connection_type == DSX_CONN_BLUETOOTH) {
        struct dsx_raw_output_bt bt_report;
        memset(&bt_report, 0, sizeof(bt_report));

        bt_report.report_id = DSX_REPORT_ID_OUTPUT_BT;
        bt_report.flags = 0;
        bt_report.seq_tag = dev->output_seq & 0x0F;
        dev->output_seq = (dev->output_seq + 1) & 0x0F;
        bt_report.tag = DSX_BT_OUTPUT_TAG;

        memcpy(&bt_report.common, &dev->staged, sizeof(struct dsx_raw_output_common));

        /* Compute CRC32 for Bluetooth report */
        uint8_t seed = DSX_CRC32_SEED_OUTPUT;
        uint32_t crc = dsx_crc32_le(0xFFFFFFFF, &seed, 1);
        crc = ~dsx_crc32_le(crc, (const uint8_t*)&bt_report, sizeof(bt_report) - 4);
        bt_report.crc32 = crc;

        return hid_write(dev->handle, (const uint8_t*)&bt_report, sizeof(bt_report));
    } else {
        /* USB Report */
        struct dsx_raw_output_usb usb_report;
        memset(&usb_report, 0, sizeof(usb_report));

        usb_report.report_id = DSX_REPORT_ID_OUTPUT_USB;
        memcpy(&usb_report.common, &dev->staged, sizeof(struct dsx_raw_output_common));

        return hid_write(dev->handle, (const uint8_t*)&usb_report, sizeof(usb_report));
    }
}

int dsx_power_off(dsx_device_t *dev)
{
    if (!dev || !dev->handle) return -1;
    if (dev->connection_type != DSX_CONN_BLUETOOTH) return -2;

    uint8_t buf[47];
    memset(buf, 0, sizeof(buf));
    buf[0] = 0x08; /* Feature report Bluetooth control */
    buf[1] = 0x02; /* Turn off */

    uint8_t seed = DSX_CRC32_SEED_FEATURE;
    uint32_t crc = dsx_crc32_le(0xFFFFFFFF, &seed, 1);
    crc = ~dsx_crc32_le(crc, buf, sizeof(buf) - 4);
    *(uint32_t*)(buf + sizeof(buf) - 4) = crc;

    return hid_send_feature_report(dev->handle, buf, sizeof(buf));
}

int dsx_read_state(dsx_device_t *dev, dsx_controller_state_t *state, int timeout_ms)
{
    if (!dev || !dev->handle || !state) return -1;

    uint8_t buf[128] = {0};
    int res = hid_read_timeout(dev->handle, buf, sizeof(buf), timeout_ms);
    if (res <= 0) return res;

    const struct dsx_raw_input_report *raw = NULL;
    bool has_full_report = false;

    if (buf[0] == DSX_REPORT_ID_INPUT_USB && res >= DSX_REPORT_LEN_INPUT_USB) {
        raw = (const struct dsx_raw_input_report *)&buf[1];
        dev->connection_type = DSX_CONN_USB;
        has_full_report = true;
    } else if (buf[0] == DSX_REPORT_ID_INPUT_BT && res >= DSX_REPORT_LEN_INPUT_BT) {
        raw = (const struct dsx_raw_input_report *)&buf[2];
        dev->connection_type = DSX_CONN_BLUETOOTH;
        has_full_report = true;
    } else if (buf[0] == 0x01 && res >= 10) {
        /* Simple BT / USB input report fallback */
        raw = (const struct dsx_raw_input_report *)&buf[1];
        has_full_report = (res >= 1 + (int)sizeof(struct dsx_raw_input_report));
    } else {
        return 0; /* Unhandled packet */
    }

    memset(state, 0, sizeof(dsx_controller_state_t));

    /* Sticks */
    state->stick_lx = raw->x;
    state->stick_ly = raw->y;
    state->stick_rx = raw->rx;
    state->stick_ry = raw->ry;
    state->lx_norm = ((float)raw->x - 128.0f) / 128.0f;
    state->ly_norm = ((float)raw->y - 128.0f) / 128.0f;
    state->rx_norm = ((float)raw->rx - 128.0f) / 128.0f;
    state->ry_norm = ((float)raw->ry - 128.0f) / 128.0f;

    /* Analog Triggers */
    state->trigger_l2 = raw->z;
    state->trigger_r2 = raw->rz;
    state->l2_norm = (float)raw->z / 255.0f;
    state->r2_norm = (float)raw->rz / 255.0f;

    /* D-pad: 4 bits in buttons[0] */
    uint8_t dpad = raw->buttons[0] & 0x0F;
    state->dpad_up    = (dpad == 0 || dpad == 1 || dpad == 7);
    state->dpad_right = (dpad == 1 || dpad == 2 || dpad == 3);
    state->dpad_down  = (dpad == 3 || dpad == 4 || dpad == 5);
    state->dpad_left  = (dpad == 5 || dpad == 6 || dpad == 7);

    /* Face buttons in buttons[0] */
    state->btn_square   = (raw->buttons[0] & 0x10) != 0;
    state->btn_cross    = (raw->buttons[0] & 0x20) != 0;
    state->btn_circle   = (raw->buttons[0] & 0x40) != 0;
    state->btn_triangle = (raw->buttons[0] & 0x80) != 0;

    /* Shoulders & Menu in buttons[1] */
    state->btn_l1       = (raw->buttons[1] & 0x01) != 0;
    state->btn_r1       = (raw->buttons[1] & 0x02) != 0;
    state->btn_l2       = (raw->buttons[1] & 0x04) != 0;
    state->btn_r2       = (raw->buttons[1] & 0x08) != 0;
    state->btn_create   = (raw->buttons[1] & 0x10) != 0;
    state->btn_options  = (raw->buttons[1] & 0x20) != 0;
    state->btn_l3       = (raw->buttons[1] & 0x40) != 0;
    state->btn_r3       = (raw->buttons[1] & 0x80) != 0;

    /* System buttons in buttons[2] */
    state->btn_ps       = (raw->buttons[2] & 0x01) != 0;
    state->btn_touchpad = (raw->buttons[2] & 0x02) != 0;
    state->btn_mute     = (raw->buttons[2] & 0x04) != 0;

    /* Copy raw button bytes for debugging & verification */
    memcpy(state->raw_buttons, raw->buttons, 4);

    if (!has_full_report) {
        snprintf(state->battery_status, sizeof(state->battery_status), "Unknown");
        return res;
    }

    /* Touchpad points */
    for (int i = 0; i < 2; i++) {
        const struct dsx_raw_touch_point *pt = &raw->points[i];
        state->touch[i].active = (pt->contact & 0x80) == 0;
        state->touch[i].id = pt->contact & 0x7F;
        state->touch[i].x = ((uint16_t)pt->x_hi << 8) | pt->x_lo;
        state->touch[i].y = ((uint16_t)pt->y_hi << 4) | pt->y_lo;
    }

    /* Motion Sensors */
    state->gyro[0] = raw->gyro[0];
    state->gyro[1] = raw->gyro[1];
    state->gyro[2] = raw->gyro[2];
    state->accel[0] = raw->accel[0];
    state->accel[1] = raw->accel[1];
    state->accel[2] = raw->accel[2];
    state->timestamp = raw->sensor_timestamp;

    /* Battery & Status */
    uint8_t batt_data = raw->status & DSX_BATTERY_CAPACITY_MASK;
    uint8_t charge_status = (raw->status & DSX_BATTERY_CHARGING_MASK) >> DSX_BATTERY_CHARGING_SHIFT;

    state->is_charging = (charge_status == 0x01);
    state->is_full = (charge_status == 0x02);

    switch (charge_status) {
        case 0x00: /* Discharging */
            state->battery_level = (batt_data * 10 + 5) > 100 ? 100 : (batt_data * 10 + 5);
            snprintf(state->battery_status, sizeof(state->battery_status), "Discharging");
            break;
        case 0x01: /* Charging */
            state->battery_level = (batt_data * 10 + 5) > 100 ? 100 : (batt_data * 10 + 5);
            snprintf(state->battery_status, sizeof(state->battery_status), "Charging");
            break;
        case 0x02: /* Full */
            state->battery_level = 100;
            snprintf(state->battery_status, sizeof(state->battery_status), "Full");
            break;
        default:
            state->battery_level = 0;
            snprintf(state->battery_status, sizeof(state->battery_status), "Unknown");
            break;
    }

    return res;
}
