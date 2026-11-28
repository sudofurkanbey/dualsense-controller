#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

#include "dsx/dualsense.h"
#include "dsx/virtual_controller.h"

static volatile bool g_running = true;

static void sigint_handler(int sig)
{
    (void)sig;
    g_running = false;
}

static int cmd_emulate(dsx_emu_mode_t mode)
{
    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: Could not open DualSense controller.\n");
        return 1;
    }

    dsx_vcontroller_t *vc = dsx_vcontroller_create(mode);
    if (!vc) {
        printf("Error: Failed to create virtual gamepad on /dev/uinput.\n");
        dsx_close(dev);
        return 1;
    }

    signal(SIGINT, sigint_handler);
    signal(SIGTERM, sigint_handler);

    printf("========================================================\n");
    printf("  Virtual Controller Active: %s\n", dsx_vcontroller_get_mode_name(mode));
    printf("  Streaming DualSense inputs to OS at 1000Hz...\n");
    printf("  Test live at: https://hardwaretester.com/gamepad\n");
    printf("  Press Ctrl+C to terminate.\n");
    printf("========================================================\n");

    while (g_running) {
        dsx_controller_state_t state;
        int res = dsx_read_state(dev, &state, 10);
        if (res > 0) {
            dsx_vcontroller_update(vc, &state);
        } else if (res < 0) {
            printf("\nController disconnected.\n");
            break;
        }
    }

    printf("\nStopping virtual controller...\n");
    dsx_vcontroller_destroy(vc);
    dsx_close(dev);
    return 0;
}

static void print_usage(const char *prog)
{
    printf("========================================================\n");
    printf("  DualSense Controller CLI (dualsense-ctl)\n");
    printf("========================================================\n");
    printf("Usage: %s <command> [options]\n\n", prog);
    printf("Commands:\n");
    printf("  list                          List connected DualSense controllers\n");
    printf("  info                          Show detailed controller status\n");
    printf("  monitor                       Live interactive terminal controller monitor\n");
    printf("  led <r> <g> <b>               Set lightbar RGB color (0-255 each)\n");
    printf("  player <1-5>                  Set player indicator LED\n");
    printf("  mic <off|on|pulse>            Set microphone mute LED\n");
    printf("  rumble <heavy> <light>        Test vibration motors (0-255 each)\n");
    printf("  emulate <x360|ds4>            Create virtual Xbox 360 or DS4 gamepad (uinput)\n");
    printf("  trigger off [side]            Disable adaptive trigger\n");
    printf("  trigger feedback [side] <pos 0-9> <strength 1-8>\n");
    printf("  trigger weapon [side] <start 2-7> <end 3-8> <strength 1-8>\n");
    printf("  trigger bow [side] <start 0-8> <end 1-8> <pull 1-8> <snap 1-8>\n");
    printf("  trigger machine [side] <start 1-8> <end 2-9> <strength 1-7> <freq 1-10>\n");
    printf("  trigger vibration [side] <pos 0-9> <amp 1-8> <freq 1-10>\n");
    printf("  poweroff                      Turn off controller (Bluetooth only)\n\n");
    printf("Side options: left, right, both (default: both)\n");
}

static dsx_trigger_side_t parse_side(const char *arg)
{
    if (!arg) return DSX_TRIGGER_BOTH;
    if (strcmp(arg, "left") == 0 || strcmp(arg, "l") == 0) return DSX_TRIGGER_LEFT;
    if (strcmp(arg, "right") == 0 || strcmp(arg, "r") == 0) return DSX_TRIGGER_RIGHT;
    return DSX_TRIGGER_BOTH;
}

static int cmd_list(void)
{
    dsx_device_info_t *list = dsx_enumerate();
    if (!list) {
        printf("No DualSense controller detected.\n");
        return 1;
    }

    int count = 0;
    for (dsx_device_info_t *cur = list; cur != NULL; cur = cur->next) {
        count++;
        const char *conn_str = (cur->connection_type == DSX_CONN_BLUETOOTH) ? "Bluetooth" : "USB";
        const char *model_str = (cur->product_id == DSX_EDGE_PRODUCT_ID) ? "DualSense Edge" : "DualSense Wireless";

        printf("[%d] %s (%04x:%04x)\n", count, model_str, cur->vendor_id, cur->product_id);
        printf("    Connection : %s\n", conn_str);
        printf("    Serial     : %s\n", cur->serial[0] ? cur->serial : "N/A");
        printf("    Path       : %s\n\n", cur->path);
    }

    dsx_free_enumeration(list);
    return 0;
}

static int cmd_info(void)
{
    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: Could not open DualSense controller.\n");
        return 1;
    }

    dsx_controller_state_t state;
    if (dsx_read_state(dev, &state, 1000) <= 0) {
        printf("Failed to read controller status.\n");
        dsx_close(dev);
        return 1;
    }

    printf("==========================================\n");
    printf(" Controller Information\n");
    printf("==========================================\n");
    printf(" Model       : %s\n", dsx_is_edge(dev) ? "DualSense Edge" : "DualSense Wireless");
    printf(" Serial      : %s\n", dsx_get_serial(dev));
    printf(" Connection  : %s\n", dsx_get_connection_type(dev) == DSX_CONN_BLUETOOTH ? "Bluetooth" : "USB");
    printf(" Battery     : %d%% (%s)\n", state.battery_level, state.battery_status);
    printf(" Charging    : %s\n", state.is_charging ? "Yes" : "No");
    printf("==========================================\n");

    dsx_close(dev);
    return 0;
}

static void draw_bar(char *buf, size_t sz, float val, int width)
{
    (void)sz;
    if (val < 0.0f) val = 0.0f;
    if (val > 1.0f) val = 1.0f;
    int filled = (int)(val * width);
    int pos = 0;
    buf[pos++] = '[';
    for (int i = 0; i < width; i++) {
        buf[pos++] = (i < filled) ? '#' : ' ';
    }
    buf[pos++] = ']';
    buf[pos] = '\0';
}

static int cmd_monitor(void)
{
    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: DualSense controller not found.\n");
        return 1;
    }

    signal(SIGINT, sigint_handler);
    printf("\033[2J\033[H"); /* Clear screen */

    dsx_controller_state_t state;
    char l2_bar[32], r2_bar[32];

    while (g_running) {
        int ret = dsx_read_state(dev, &state, 100);
        if (ret < 0) {
            printf("\nController disconnected.\n");
            break;
        } else if (ret == 0) {
            continue;
        }

        draw_bar(l2_bar, sizeof(l2_bar), state.l2_norm, 16);
        draw_bar(r2_bar, sizeof(r2_bar), state.r2_norm, 16);

        printf("\033[H"); /* Move cursor to home */
        printf("====================================================================\n");
        printf(" DUALSENSE LIVE CONTROLLER MONITOR  [Press Ctrl+C to Exit]\n");
        printf("====================================================================\n");
        printf(" Connection: %-12s | Battery: %3d%% [%-11s]\n",
               dsx_get_connection_type(dev) == DSX_CONN_BLUETOOTH ? "Bluetooth" : "USB",
               state.battery_level, state.battery_status);
        printf("--------------------------------------------------------------------\n");
        printf(" STICKS & TRIGGERS:\n");
        printf("   Left Stick  : X: %4d (%+0.2f)  Y: %4d (%+0.2f)\n",
               state.stick_lx, state.lx_norm, state.stick_ly, state.ly_norm);
        printf("   Right Stick : X: %4d (%+0.2f)  Y: %4d (%+0.2f)\n",
               state.stick_rx, state.rx_norm, state.stick_ry, state.ry_norm);
        printf("   L2 Trigger  : %4d %s\n", state.trigger_l2, l2_bar);
        printf("   R2 Trigger  : %4d %s\n", state.trigger_r2, r2_bar);
        printf("--------------------------------------------------------------------\n");
        printf(" BUTTONS PRESSED:\n   ");

        if (state.dpad_up) printf("[UP] ");
        if (state.dpad_down) printf("[DOWN] ");
        if (state.dpad_left) printf("[LEFT] ");
        if (state.dpad_right) printf("[RIGHT] ");
        if (state.btn_cross) printf("[CROSS] ");
        if (state.btn_circle) printf("[CIRCLE] ");
        if (state.btn_square) printf("[SQUARE] ");
        if (state.btn_triangle) printf("[TRIANGLE] ");
        if (state.btn_l1) printf("[L1] ");
        if (state.btn_r1) printf("[R1] ");
        if (state.btn_l2) printf("[L2-Click] ");
        if (state.btn_r2) printf("[R2-Click] ");
        if (state.btn_l3) printf("[L3] ");
        if (state.btn_r3) printf("[R3] ");
        if (state.btn_create) printf("[CREATE] ");
        if (state.btn_options) printf("[OPTIONS] ");
        if (state.btn_ps) printf("[PS] ");
        if (state.btn_touchpad) printf("[TOUCHPAD] ");
        if (state.btn_mute) printf("[MUTE] ");
        printf("\033[K\n");

        printf("--------------------------------------------------------------------\n");
        printf(" TOUCHPAD & MOTION:\n");
        printf("   Touch 0: %-8s (X:%4d, Y:%4d) | Touch 1: %-8s (X:%4d, Y:%4d)\n",
               state.touch[0].active ? "ACTIVE" : "UP", state.touch[0].x, state.touch[0].y,
               state.touch[1].active ? "ACTIVE" : "UP", state.touch[1].x, state.touch[1].y);
        printf("   Gyro : X: %+6d  Y: %+6d  Z: %+6d\n", state.gyro[0], state.gyro[1], state.gyro[2]);
        printf("   Accel: X: %+6d  Y: %+6d  Z: %+6d\n", state.accel[0], state.accel[1], state.accel[2]);
        printf("====================================================================\033[J\n");

        usleep(10000); /* ~100Hz refresh for terminal UI */
    }

    dsx_close(dev);
    printf("\nMonitor exited cleanly.\n");
    return 0;
}

static int cmd_led(int r, int g, int b)
{
    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: DualSense controller not found.\n");
        return 1;
    }

    dsx_set_lightbar(dev, (uint8_t)r, (uint8_t)g, (uint8_t)b);
    int res = dsx_send_report(dev);
    if (res < 0) {
        printf("Failed to set lightbar color.\n");
        dsx_close(dev);
        return 1;
    }

    printf("Lightbar set to RGB(%d, %d, %d) over %s.\n",
           r, g, b, dsx_get_connection_type(dev) == DSX_CONN_BLUETOOTH ? "Bluetooth" : "USB");
    dsx_close(dev);
    return 0;
}

static int cmd_player(int p)
{
    if (p < 1 || p > 5) {
        printf("Player must be between 1 and 5.\n");
        return 1;
    }

    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: DualSense controller not found.\n");
        return 1;
    }

    /* Standard DualSense player LED masks:
       Player 1: Center LED (0x04)
       Player 2: Two LEDs (0x0A)
       Player 3: Three LEDs (0x15)
       Player 4: Four LEDs (0x1B)
       Player 5: All Five LEDs (0x1F)
    */
    static const uint8_t player_masks[] = {0x00, 0x04, 0x0A, 0x15, 0x1B, 0x1F};
    dsx_set_player_leds(dev, player_masks[p]);
    dsx_send_report(dev);

    printf("Player indicator set to Player %d.\n", p);
    dsx_close(dev);
    return 0;
}

static int cmd_mic(const char *mode)
{
    dsx_mic_led_t m = DSX_MIC_LED_OFF;
    if (strcmp(mode, "on") == 0) m = DSX_MIC_LED_ON;
    else if (strcmp(mode, "pulse") == 0) m = DSX_MIC_LED_PULSE;

    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: DualSense controller not found.\n");
        return 1;
    }

    dsx_set_mic_led(dev, m);
    dsx_send_report(dev);
    printf("Mic LED set to %s.\n", mode);
    dsx_close(dev);
    return 0;
}

static int cmd_rumble(int heavy, int light)
{
    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: DualSense controller not found.\n");
        return 1;
    }

    dsx_set_rumble(dev, (uint8_t)heavy, (uint8_t)light);
    dsx_send_report(dev);
    printf("Rumble activated: Heavy=%d, Light=%d. Stopping in 1.5 seconds...\n", heavy, light);

    sleep(1);
    usleep(500000);

    dsx_set_rumble(dev, 0, 0);
    dsx_send_report(dev);
    printf("Rumble stopped.\n");

    dsx_close(dev);
    return 0;
}

static int cmd_poweroff(void)
{
    dsx_device_t *dev = dsx_open_first();
    if (!dev) {
        printf("Error: DualSense controller not found.\n");
        return 1;
    }

    if (dsx_get_connection_type(dev) != DSX_CONN_BLUETOOTH) {
        printf("Power off command is only supported over Bluetooth connections.\n");
        dsx_close(dev);
        return 1;
    }

    int res = dsx_power_off(dev);
    if (res < 0) {
        printf("Failed to send power off command.\n");
    } else {
        printf("Controller powered down successfully.\n");
    }

    dsx_close(dev);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (dsx_init() < 0) {
        fprintf(stderr, "Failed to initialize HIDAPI library.\n");
        return 1;
    }

    const char *cmd = argv[1];
    int ret = 0;

    if (strcmp(cmd, "list") == 0) {
        ret = cmd_list();
    } else if (strcmp(cmd, "info") == 0) {
        ret = cmd_info();
    } else if (strcmp(cmd, "monitor") == 0) {
        ret = cmd_monitor();
    } else if (strcmp(cmd, "led") == 0) {
        if (argc < 5) {
            printf("Usage: %s led <r> <g> <b>\n", argv[0]);
            ret = 1;
        } else {
            ret = cmd_led(atoi(argv[2]), atoi(argv[3]), atoi(argv[4]));
        }
    } else if (strcmp(cmd, "player") == 0) {
        if (argc < 3) {
            printf("Usage: %s player <1-5>\n", argv[0]);
            ret = 1;
        } else {
            ret = cmd_player(atoi(argv[2]));
        }
    } else if (strcmp(cmd, "mic") == 0) {
        if (argc < 3) {
            printf("Usage: %s mic <off|on|pulse>\n", argv[0]);
            ret = 1;
        } else {
            ret = cmd_mic(argv[2]);
        }
    } else if (strcmp(cmd, "rumble") == 0) {
        int heavy = (argc >= 3) ? atoi(argv[2]) : 255;
        int light = (argc >= 4) ? atoi(argv[3]) : 255;
        ret = cmd_rumble(heavy, light);
    } else if (strcmp(cmd, "emulate") == 0) {
        dsx_emu_mode_t mode = DSX_EMU_XBOX360;
        if (argc >= 3 && (strcmp(argv[2], "ds4") == 0 || strcmp(argv[2], "dualshock4") == 0)) {
            mode = DSX_EMU_DS4;
        }
        ret = cmd_emulate(mode);
    } else if (strcmp(cmd, "poweroff") == 0) {
        ret = cmd_poweroff();
    } else if (strcmp(cmd, "trigger") == 0) {
        if (argc < 3) {
            printf("Usage: %s trigger <off|feedback|weapon|bow|machine|vibration> ...\n", argv[0]);
            ret = 1;
        } else {
            const char *sub = argv[2];
            dsx_device_t *dev = dsx_open_first();
            if (!dev) {
                printf("Error: DualSense controller not found.\n");
                dsx_cleanup();
                return 1;
            }

            if (strcmp(sub, "off") == 0) {
                dsx_trigger_side_t side = (argc >= 4) ? parse_side(argv[3]) : DSX_TRIGGER_BOTH;
                dsx_trigger_set_off(dev, side);
                dsx_send_report(dev);
                printf("Trigger set to OFF.\n");
            } else if (strcmp(sub, "feedback") == 0) {
                dsx_trigger_side_t side = (argc >= 6) ? parse_side(argv[3]) : DSX_TRIGGER_BOTH;
                int pos = (argc >= 6) ? atoi(argv[4]) : (argc >= 5 ? atoi(argv[3]) : 0);
                int strength = (argc >= 6) ? atoi(argv[5]) : (argc >= 5 ? atoi(argv[4]) : 5);
                dsx_trigger_set_feedback(dev, side, (uint8_t)pos, (uint8_t)strength);
                dsx_send_report(dev);
                printf("Trigger FEEDBACK activated (pos=%d, strength=%d).\n", pos, strength);
            } else if (strcmp(sub, "weapon") == 0) {
                dsx_trigger_side_t side = (argc >= 7) ? parse_side(argv[3]) : DSX_TRIGGER_BOTH;
                int start = (argc >= 7) ? atoi(argv[4]) : 2;
                int end = (argc >= 7) ? atoi(argv[5]) : 6;
                int strength = (argc >= 7) ? atoi(argv[6]) : 7;
                dsx_trigger_set_weapon(dev, side, (uint8_t)start, (uint8_t)end, (uint8_t)strength);
                dsx_send_report(dev);
                printf("Trigger WEAPON activated (start=%d, end=%d, strength=%d).\n", start, end, strength);
            } else if (strcmp(sub, "bow") == 0) {
                dsx_trigger_side_t side = (argc >= 8) ? parse_side(argv[3]) : DSX_TRIGGER_BOTH;
                int start = (argc >= 8) ? atoi(argv[4]) : 1;
                int end = (argc >= 8) ? atoi(argv[5]) : 7;
                int pull = (argc >= 8) ? atoi(argv[6]) : 6;
                int snap = (argc >= 8) ? atoi(argv[7]) : 8;
                dsx_trigger_set_bow(dev, side, (uint8_t)start, (uint8_t)end, (uint8_t)pull, (uint8_t)snap);
                dsx_send_report(dev);
                printf("Trigger BOW activated (start=%d, end=%d, pull=%d, snap=%d).\n", start, end, pull, snap);
            } else if (strcmp(sub, "machine") == 0) {
                dsx_trigger_side_t side = (argc >= 8) ? parse_side(argv[3]) : DSX_TRIGGER_BOTH;
                int start = (argc >= 8) ? atoi(argv[4]) : 1;
                int end = (argc >= 8) ? atoi(argv[5]) : 8;
                int strength = (argc >= 8) ? atoi(argv[6]) : 6;
                int freq = (argc >= 8) ? atoi(argv[7]) : 4;
                dsx_trigger_set_machine(dev, side, (uint8_t)start, (uint8_t)end, (uint8_t)strength, (uint8_t)freq);
                dsx_send_report(dev);
                printf("Trigger MACHINE activated (start=%d, end=%d, strength=%d, freq=%d).\n", start, end, strength, freq);
            } else if (strcmp(sub, "vibration") == 0) {
                dsx_trigger_side_t side = (argc >= 7) ? parse_side(argv[3]) : DSX_TRIGGER_BOTH;
                int pos = (argc >= 7) ? atoi(argv[4]) : 0;
                int amp = (argc >= 7) ? atoi(argv[5]) : 6;
                int freq = (argc >= 7) ? atoi(argv[6]) : 4;
                dsx_trigger_set_vibration(dev, side, (uint8_t)pos, (uint8_t)amp, (uint8_t)freq);
                dsx_send_report(dev);
                printf("Trigger VIBRATION activated (pos=%d, amp=%d, freq=%d).\n", pos, amp, freq);
            } else {
                printf("Unknown trigger mode: %s\n", sub);
                ret = 1;
            }
            dsx_close(dev);
        }
    } else {
        print_usage(argv[0]);
        ret = 1;
    }

    dsx_cleanup();
    return ret;
}
