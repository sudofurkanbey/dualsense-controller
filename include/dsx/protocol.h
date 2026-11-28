#ifndef DSX_PROTOCOL_H
#define DSX_PROTOCOL_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DSX_VENDOR_ID          0x054c
#define DSX_PRODUCT_ID         0x0ce6  /* Standard DualSense */
#define DSX_EDGE_PRODUCT_ID    0x0df2  /* DualSense Edge */

/* Bluetooth CRC32 seeds */
#define DSX_CRC32_SEED_INPUT   0xA1
#define DSX_CRC32_SEED_OUTPUT  0xA2
#define DSX_CRC32_SEED_FEATURE 0x53

/* Report IDs and Sizes */
#define DSX_REPORT_ID_INPUT_USB     0x01
#define DSX_REPORT_LEN_INPUT_USB    64
#define DSX_REPORT_ID_INPUT_BT      0x31
#define DSX_REPORT_LEN_INPUT_BT     78

#define DSX_REPORT_ID_OUTPUT_USB    0x02
#define DSX_REPORT_LEN_OUTPUT_USB   63
#define DSX_REPORT_ID_OUTPUT_BT     0x31
#define DSX_REPORT_LEN_OUTPUT_BT    78

#define DSX_BT_OUTPUT_TAG           0x10

/* Adaptive Trigger Effect Modes */
#define DSX_TRIGGER_EFFECT_OFF        0x05
#define DSX_TRIGGER_EFFECT_FEEDBACK   0x21  /* Resistance */
#define DSX_TRIGGER_EFFECT_BOW        0x22  /* Bow and arrow */
#define DSX_TRIGGER_EFFECT_GALLOPING  0x23  /* Galloping effect */
#define DSX_TRIGGER_EFFECT_WEAPON     0x25  /* Semi-auto weapon break */
#define DSX_TRIGGER_EFFECT_VIBRATION  0x26  /* Continuous vibration */
#define DSX_TRIGGER_EFFECT_MACHINE    0x27  /* Automatic machine gun recoil */

/* Output valid flags */
#define DSX_FLAG0_COMPATIBLE_VIBRATION (1 << 0)
#define DSX_FLAG0_HAPTICS_SELECT       (1 << 1)
#define DSX_FLAG0_RIGHT_TRIGGER        (1 << 2)
#define DSX_FLAG0_LEFT_TRIGGER         (1 << 3)
#define DSX_FLAG0_HEADPHONE_VOL        (1 << 4)
#define DSX_FLAG0_SPEAKER_VOL          (1 << 5)
#define DSX_FLAG0_MIC_VOL              (1 << 6)
#define DSX_FLAG0_AUDIO_CONTROL        (1 << 7)

#define DSX_FLAG1_MIC_MUTE_LED         (1 << 0)
#define DSX_FLAG1_POWER_SAVE           (1 << 1)
#define DSX_FLAG1_LIGHTBAR             (1 << 2)
#define DSX_FLAG1_RELEASE_LEDS         (1 << 3)
#define DSX_FLAG1_PLAYER_INDICATOR     (1 << 4)

#define DSX_FLAG2_LED_BRIGHTNESS       (1 << 0)
#define DSX_FLAG2_LIGHTBAR_SETUP       (1 << 1)
#define DSX_FLAG2_COMPATIBLE_VIB2      (1 << 2)

#define DSX_LIGHTBAR_SETUP_LIGHT_ON    (1 << 0)
#define DSX_LIGHTBAR_SETUP_LIGHT_OUT   (1 << 1)

#define DSX_BATTERY_CAPACITY_MASK      0x0F
#define DSX_BATTERY_CHARGING_MASK      0xF0
#define DSX_BATTERY_CHARGING_SHIFT     4

#pragma pack(push, 1)

/* Touchpad touch point */
struct dsx_raw_touch_point {
    uint8_t contact; /* Bit 7: active (0 = active, 1 = inactive) */
    uint8_t x_lo;
    uint8_t x_hi:4, y_lo:4;
    uint8_t y_hi;
};

/* Core input report (excluding any BT/USB report headers) */
struct dsx_raw_input_report {
    uint8_t x, y;          /* Left stick */
    uint8_t rx, ry;        /* Right stick */
    uint8_t z, rz;          /* L2 / R2 analog */
    uint8_t seq_number;
    uint8_t buttons[4];    /* Button bitfields */
    uint8_t reserved[4];

    /* Motion sensors */
    int16_t gyro[3];       /* Pitch, Yaw, Roll */
    int16_t accel[3];      /* X, Y, Z */
    uint32_t sensor_timestamp;
    uint8_t reserved2;

    /* Touchpad points */
    struct dsx_raw_touch_point points[2];

    uint8_t reserved3[12];
    uint8_t status;        /* Battery status */
    uint8_t reserved4[10];
};

/* Common output report payload between USB and Bluetooth */
struct dsx_raw_output_common {
    uint8_t valid_flag0;
    uint8_t valid_flag1;

    /* DualShock 4 compatibility rumble motors */
    uint8_t motor_right; /* Small/high-frequency motor */
    uint8_t motor_left;  /* Heavy/low-frequency motor */

    /* Audio controls */
    uint8_t headphone_audio_volume;
    uint8_t speaker_audio_volume;
    uint8_t internal_microphone_volume;
    uint8_t audio_flags;
    uint8_t mute_button_led; /* 0 = off, 1 = solid, 2 = pulse */

    uint8_t power_save_control;

    /* Right trigger motor */
    uint8_t right_trigger_motor_mode;
    uint8_t right_trigger_param[10];

    /* Left trigger motor */
    uint8_t left_trigger_motor_mode;
    uint8_t left_trigger_param[10];

    uint32_t host_timestamp;

    uint8_t reduce_motor_power;
    uint8_t audio_flags2;

    /* LEDs and Lightbar */
    uint8_t valid_flag2;
    uint8_t haptics_flags;
    uint8_t reserved3[1];
    uint8_t lightbar_setup;
    uint8_t led_brightness;
    uint8_t player_leds;     /* Player 1-5 LEDs */
    uint8_t lightbar_red;
    uint8_t lightbar_green;
    uint8_t lightbar_blue;
};

/* USB Output Report (Report ID 0x02) */
struct dsx_raw_output_usb {
    uint8_t report_id;
    union {
        struct dsx_raw_output_common common;
        uint8_t data[62];
    };
};

/* Bluetooth Output Report (Report ID 0x31) */
struct dsx_raw_output_bt {
    uint8_t report_id;   /* 0x31 */
    uint8_t flags:4;
    uint8_t seq_tag:4;
    uint8_t tag;         /* DSX_BT_OUTPUT_TAG (0x10) */
    union {
        struct dsx_raw_output_common common;
        uint8_t data[71];
    };
    uint32_t crc32;      /* CRC32 of seed + report data */
};

#pragma pack(pop)

#ifdef __cplusplus
}
#endif

#endif /* DSX_PROTOCOL_H */
