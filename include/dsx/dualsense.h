#ifndef DSX_DUALSENSE_H
#define DSX_DUALSENSE_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "dsx/protocol.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DSX_CONN_UNKNOWN = 0,
    DSX_CONN_USB,
    DSX_CONN_BLUETOOTH
} dsx_connection_type_t;

typedef enum {
    DSX_TRIGGER_LEFT = 0,
    DSX_TRIGGER_RIGHT = 1,
    DSX_TRIGGER_BOTH = 2
} dsx_trigger_side_t;

typedef enum {
    DSX_MIC_LED_OFF = 0,
    DSX_MIC_LED_ON = 1,
    DSX_MIC_LED_PULSE = 2
} dsx_mic_led_t;

/* Parsed user-friendly controller state */
typedef struct {
    /* Sticks: raw (0-255, center ~128) and normalized (-1.0 to +1.0) */
    uint8_t stick_lx, stick_ly;
    uint8_t stick_rx, stick_ry;
    float lx_norm, ly_norm;
    float rx_norm, ry_norm;

    /* Analog triggers: 0 (released) to 255 (fully pressed) */
    uint8_t trigger_l2;
    uint8_t trigger_r2;
    float l2_norm;
    float r2_norm;

    /* D-pad */
    bool dpad_up;
    bool dpad_right;
    bool dpad_down;
    bool dpad_left;

    /* Face buttons */
    bool btn_cross;
    bool btn_circle;
    bool btn_square;
    bool btn_triangle;

    /* Shoulder buttons */
    bool btn_l1;
    bool btn_r1;
    bool btn_l2; /* Digital trigger click */
    bool btn_r2;

    /* Thumbstick clicks */
    bool btn_l3;
    bool btn_r3;

    /* System & Menu buttons */
    bool btn_create;
    bool btn_options;
    bool btn_ps;
    bool btn_touchpad;
    bool btn_mute;

    /* Raw button bytes for debugging */
    uint8_t raw_buttons[4];

    /* Touchpad (up to 2 points) */
    struct {
        bool active;
        uint8_t id;
        uint16_t x; /* 0 - 1920 */
        uint16_t y; /* 0 - 1080 */
    } touch[2];

    /* Motion sensors (IMU) */
    int16_t gyro[3];   /* Pitch, Yaw, Roll */
    int16_t accel[3];  /* X, Y, Z */
    uint32_t timestamp;

    /* Battery & Power */
    uint8_t battery_level; /* 0 - 100% */
    bool is_charging;
    bool is_full;
    char battery_status[24];
} dsx_controller_state_t;

/* Opaque device handle */
typedef struct dsx_device dsx_device_t;

/* Discovered device metadata */
typedef struct dsx_device_info {
    char path[256];
    char serial[32];
    uint16_t vendor_id;
    uint16_t product_id;
    dsx_connection_type_t connection_type;
    struct dsx_device_info *next;
} dsx_device_info_t;

/* Library initialization & discovery */
int dsx_init(void);
void dsx_cleanup(void);

dsx_device_info_t* dsx_enumerate(void);
void dsx_free_enumeration(dsx_device_info_t *list);

/* Connection management */
dsx_device_t* dsx_open(const char *serial_or_path);
dsx_device_t* dsx_open_first(void);
void dsx_close(dsx_device_t *dev);

dsx_connection_type_t dsx_get_connection_type(const dsx_device_t *dev);
const char* dsx_get_serial(const dsx_device_t *dev);
uint16_t dsx_get_product_id(const dsx_device_t *dev);
bool dsx_is_edge(const dsx_device_t *dev);

/* Input reading */
int dsx_read_state(dsx_device_t *dev, dsx_controller_state_t *state, int timeout_ms);

/* Output commands (staged in device pending buffer) */
void dsx_set_lightbar(dsx_device_t *dev, uint8_t r, uint8_t g, uint8_t b);
void dsx_set_led_brightness(dsx_device_t *dev, uint8_t brightness_level); /* 0 = bright, 1 = mid, 2 = dim */
void dsx_set_player_leds(dsx_device_t *dev, uint8_t player_mask); /* 1-5 leds: e.g. 0x04 for player 1 center */
void dsx_set_mic_led(dsx_device_t *dev, dsx_mic_led_t mode);
void dsx_set_rumble(dsx_device_t *dev, uint8_t heavy_motor, uint8_t light_motor);

/* Adaptive Triggers */
void dsx_trigger_set_off(dsx_device_t *dev, dsx_trigger_side_t side);
void dsx_trigger_set_feedback(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t position, uint8_t strength);
void dsx_trigger_set_weapon(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t start_pos, uint8_t end_pos, uint8_t strength);
void dsx_trigger_set_bow(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t start_pos, uint8_t end_pos, uint8_t pull_strength, uint8_t snap_force);
void dsx_trigger_set_machine(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t start_pos, uint8_t end_pos, uint8_t strength, uint8_t frequency);
void dsx_trigger_set_vibration(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t position, uint8_t amplitude, uint8_t frequency);
void dsx_trigger_set_raw(dsx_device_t *dev, dsx_trigger_side_t side, uint8_t mode, const uint8_t params[10]);

/* Send staged output report over USB or Bluetooth (calculates BT CRC32 automatically) */
int dsx_send_report(dsx_device_t *dev);

/* Bluetooth Power Off command */
int dsx_power_off(dsx_device_t *dev);

#ifdef __cplusplus
}
#endif

#endif /* DSX_DUALSENSE_H */
