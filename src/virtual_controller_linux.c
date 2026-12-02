#if defined(__linux__)

#include "dsx/virtual_controller.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <linux/uinput.h>

struct dsx_vcontroller {
    int fd;
    dsx_emu_mode_t mode;
};

static void setup_abs(int fd, unsigned int code, int min, int max, int fuzz, int flat)
{
    ioctl(fd, UI_SET_ABSBIT, code);
#ifdef UI_ABS_SETUP
    struct uinput_abs_setup s;
    memset(&s, 0, sizeof(s));
    s.code = code;
    s.absinfo.minimum = min;
    s.absinfo.maximum = max;
    s.absinfo.fuzz = fuzz;
    s.absinfo.flat = flat;
    ioctl(fd, UI_ABS_SETUP, &s);
#endif
}

static dsx_vcontroller_t* create_uinput_xbox360(void)
{
    int fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (fd < 0) {
        perror("DualSenseController: Failed to open /dev/uinput");
        return NULL;
    }

    ioctl(fd, UI_SET_EVBIT, EV_KEY);
    ioctl(fd, UI_SET_KEYBIT, BTN_A);
    ioctl(fd, UI_SET_KEYBIT, BTN_B);
    ioctl(fd, UI_SET_KEYBIT, BTN_X);
    ioctl(fd, UI_SET_KEYBIT, BTN_Y);
    ioctl(fd, UI_SET_KEYBIT, BTN_TL);
    ioctl(fd, UI_SET_KEYBIT, BTN_TR);
    ioctl(fd, UI_SET_KEYBIT, BTN_SELECT);
    ioctl(fd, UI_SET_KEYBIT, BTN_START);
    ioctl(fd, UI_SET_KEYBIT, BTN_MODE);
    ioctl(fd, UI_SET_KEYBIT, BTN_THUMBL);
    ioctl(fd, UI_SET_KEYBIT, BTN_THUMBR);

    ioctl(fd, UI_SET_EVBIT, EV_ABS);
    setup_abs(fd, ABS_X, -32768, 32767, 16, 128);
    setup_abs(fd, ABS_Y, -32768, 32767, 16, 128);
    setup_abs(fd, ABS_RX, -32768, 32767, 16, 128);
    setup_abs(fd, ABS_RY, -32768, 32767, 16, 128);
    setup_abs(fd, ABS_Z, 0, 255, 0, 0);   // LT
    setup_abs(fd, ABS_RZ, 0, 255, 0, 0);  // RT
    setup_abs(fd, ABS_HAT0X, -1, 1, 0, 0); // D-Pad X
    setup_abs(fd, ABS_HAT0Y, -1, 1, 0, 0); // D-Pad Y

#ifdef UI_DEV_SETUP
    struct uinput_setup usetup;
    memset(&usetup, 0, sizeof(usetup));
    usetup.id.bustype = BUS_USB;
    usetup.id.vendor = 0x045e;  // Microsoft
    usetup.id.product = 0x028e; // Xbox 360 Controller
    usetup.id.version = 0x0114;
    strncpy(usetup.name, "Microsoft X-Box 360 pad", UINPUT_MAX_NAME_SIZE - 1);

    if (ioctl(fd, UI_DEV_SETUP, &usetup) < 0) {
        perror("DualSenseController: UI_DEV_SETUP failed");
        close(fd);
        return NULL;
    }
#else
    struct uinput_user_dev udev;
    memset(&udev, 0, sizeof(udev));
    strncpy(udev.name, "Microsoft X-Box 360 pad", UINPUT_MAX_NAME_SIZE - 1);
    udev.id.bustype = BUS_USB;
    udev.id.vendor = 0x045e;
    udev.id.product = 0x028e;
    udev.id.version = 0x0114;
    udev.absmin[ABS_X] = -32768; udev.absmax[ABS_X] = 32767;
    udev.absmin[ABS_Y] = -32768; udev.absmax[ABS_Y] = 32767;
    udev.absmin[ABS_RX] = -32768; udev.absmax[ABS_RX] = 32767;
    udev.absmin[ABS_RY] = -32768; udev.absmax[ABS_RY] = 32767;
    udev.absmin[ABS_Z] = 0; udev.absmax[ABS_Z] = 255;
    udev.absmin[ABS_RZ] = 0; udev.absmax[ABS_RZ] = 255;
    udev.absmin[ABS_HAT0X] = -1; udev.absmax[ABS_HAT0X] = 1;
    udev.absmin[ABS_HAT0Y] = -1; udev.absmax[ABS_HAT0Y] = 1;
    if (write(fd, &udev, sizeof(udev)) < 0) {
        perror("DualSenseController: uinput_user_dev write failed");
        close(fd);
        return NULL;
    }
#endif

    if (ioctl(fd, UI_DEV_CREATE) < 0) {
        perror("DualSenseController: UI_DEV_CREATE failed");
        close(fd);
        return NULL;
    }

    dsx_vcontroller_t *vc = (dsx_vcontroller_t*)malloc(sizeof(dsx_vcontroller_t));
    if (!vc) {
        ioctl(fd, UI_DEV_DESTROY);
        close(fd);
        return NULL;
    }
    vc->fd = fd;
    vc->mode = DSX_EMU_XBOX360;
    return vc;
}

static dsx_vcontroller_t* create_uinput_ds4(void)
{
    int fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (fd < 0) {
        perror("DualSenseController: Failed to open /dev/uinput");
        return NULL;
    }

    ioctl(fd, UI_SET_EVBIT, EV_KEY);
    ioctl(fd, UI_SET_KEYBIT, BTN_SOUTH); // Cross
    ioctl(fd, UI_SET_KEYBIT, BTN_EAST);  // Circle
    ioctl(fd, UI_SET_KEYBIT, BTN_NORTH); // Triangle
    ioctl(fd, UI_SET_KEYBIT, BTN_WEST);  // Square
    ioctl(fd, UI_SET_KEYBIT, BTN_TL);    // L1
    ioctl(fd, UI_SET_KEYBIT, BTN_TR);    // R1
    ioctl(fd, UI_SET_KEYBIT, BTN_TL2);   // L2 (digital click)
    ioctl(fd, UI_SET_KEYBIT, BTN_TR2);   // R2 (digital click)
    ioctl(fd, UI_SET_KEYBIT, BTN_SELECT); // Share
    ioctl(fd, UI_SET_KEYBIT, BTN_START);  // Options
    ioctl(fd, UI_SET_KEYBIT, BTN_MODE);   // PS
    ioctl(fd, UI_SET_KEYBIT, BTN_THUMBL); // L3
    ioctl(fd, UI_SET_KEYBIT, BTN_THUMBR); // R3

    ioctl(fd, UI_SET_EVBIT, EV_ABS);
    setup_abs(fd, ABS_X, 0, 255, 0, 0);
    setup_abs(fd, ABS_Y, 0, 255, 0, 0);
    setup_abs(fd, ABS_RX, 0, 255, 0, 0);  // Right Stick X
    setup_abs(fd, ABS_RY, 0, 255, 0, 0);  // Right Stick Y
    setup_abs(fd, ABS_Z, 0, 255, 0, 0);   // L2 trigger analog
    setup_abs(fd, ABS_RZ, 0, 255, 0, 0);  // R2 trigger analog
    setup_abs(fd, ABS_HAT0X, -1, 1, 0, 0);
    setup_abs(fd, ABS_HAT0Y, -1, 1, 0, 0);

#ifdef UI_DEV_SETUP
    struct uinput_setup usetup;
    memset(&usetup, 0, sizeof(usetup));
    usetup.id.bustype = BUS_USB;
    usetup.id.vendor = 0x054c;  // Sony Corp.
    usetup.id.product = 0x05c4; // DualShock 4
    usetup.id.version = 0x8111; // Patched bcdHID (0x8000 mask) for modern Linux/Chromium mapping
    strncpy(usetup.name, "Sony Interactive Entertainment Wireless Controller", UINPUT_MAX_NAME_SIZE - 1);

    if (ioctl(fd, UI_DEV_SETUP, &usetup) < 0) {
        perror("DualSenseController: UI_DEV_SETUP failed");
        close(fd);
        return NULL;
    }
#endif

    if (ioctl(fd, UI_DEV_CREATE) < 0) {
        perror("DualSenseController: UI_DEV_CREATE failed");
        close(fd);
        return NULL;
    }

    dsx_vcontroller_t *vc = (dsx_vcontroller_t*)malloc(sizeof(dsx_vcontroller_t));
    if (!vc) {
        ioctl(fd, UI_DEV_DESTROY);
        close(fd);
        return NULL;
    }
    vc->fd = fd;
    vc->mode = DSX_EMU_DS4;
    return vc;
}

dsx_vcontroller_t* dsx_vcontroller_create_linux(dsx_emu_mode_t mode)
{
    if (mode == DSX_EMU_XBOX360) {
        return create_uinput_xbox360();
    } else if (mode == DSX_EMU_DS4) {
        return create_uinput_ds4();
    }
    return NULL;
}

static inline void emit_event(int fd, int type, int code, int val)
{
    struct input_event ie;
    memset(&ie, 0, sizeof(ie));
    ie.type = type;
    ie.code = code;
    ie.value = val;
    write(fd, &ie, sizeof(ie));
}

int dsx_vcontroller_update_linux(dsx_vcontroller_t *vc, const dsx_controller_state_t *state)
{
    if (!vc || vc->fd < 0 || !state) return -1;

    if (vc->mode == DSX_EMU_XBOX360) {
        // Face buttons (Cross=A, Circle=B, Square=X, Triangle=Y)
        emit_event(vc->fd, EV_KEY, BTN_A, state->btn_cross);
        emit_event(vc->fd, EV_KEY, BTN_B, state->btn_circle);
        emit_event(vc->fd, EV_KEY, BTN_X, state->btn_square);
        emit_event(vc->fd, EV_KEY, BTN_Y, state->btn_triangle);

        // Bumpers & Thumb clicks
        emit_event(vc->fd, EV_KEY, BTN_TL, state->btn_l1);
        emit_event(vc->fd, EV_KEY, BTN_TR, state->btn_r1);
        emit_event(vc->fd, EV_KEY, BTN_THUMBL, state->btn_l3);
        emit_event(vc->fd, EV_KEY, BTN_THUMBR, state->btn_r3);

        // System buttons (Create/Share=Back, Options=Start, PS=Guide)
        emit_event(vc->fd, EV_KEY, BTN_SELECT, state->btn_create);
        emit_event(vc->fd, EV_KEY, BTN_START, state->btn_options);
        emit_event(vc->fd, EV_KEY, BTN_MODE, state->btn_ps);

        // D-Pad Hat (-1, 0, 1)
        int hat_x = (state->dpad_right ? 1 : 0) - (state->dpad_left ? 1 : 0);
        int hat_y = (state->dpad_down ? 1 : 0) - (state->dpad_up ? 1 : 0);
        emit_event(vc->fd, EV_ABS, ABS_HAT0X, hat_x);
        emit_event(vc->fd, EV_ABS, ABS_HAT0Y, hat_y);

        // Analog Sticks (Up is negative, Down is positive in Linux input subsystem)
        int32_t lx = (int32_t)(state->lx_norm * 32767.0f);
        int32_t ly = (int32_t)(state->ly_norm * 32767.0f);
        int32_t rx = (int32_t)(state->rx_norm * 32767.0f);
        int32_t ry = (int32_t)(state->ry_norm * 32767.0f);

        emit_event(vc->fd, EV_ABS, ABS_X, lx);
        emit_event(vc->fd, EV_ABS, ABS_Y, ly);
        emit_event(vc->fd, EV_ABS, ABS_RX, rx);
        emit_event(vc->fd, EV_ABS, ABS_RY, ry);

        // Analog Triggers (0 - 255)
        int32_t lt = (int32_t)(state->l2_norm * 255.0f);
        int32_t rt = (int32_t)(state->r2_norm * 255.0f);
        emit_event(vc->fd, EV_ABS, ABS_Z, lt);
        emit_event(vc->fd, EV_ABS, ABS_RZ, rt);

        // Sync report
        emit_event(vc->fd, EV_SYN, SYN_REPORT, 0);
        return 0;
    } else if (vc->mode == DSX_EMU_DS4) {
        emit_event(vc->fd, EV_KEY, BTN_SOUTH, state->btn_cross);
        emit_event(vc->fd, EV_KEY, BTN_EAST, state->btn_circle);
        emit_event(vc->fd, EV_KEY, BTN_WEST, state->btn_square);
        emit_event(vc->fd, EV_KEY, BTN_NORTH, state->btn_triangle);

        int32_t lt = state->trigger_l2;
        int32_t rt = state->trigger_r2;

        emit_event(vc->fd, EV_KEY, BTN_TL, state->btn_l1);
        emit_event(vc->fd, EV_KEY, BTN_TR, state->btn_r1);
        emit_event(vc->fd, EV_KEY, BTN_TL2, state->btn_l2 || (lt > 25));
        emit_event(vc->fd, EV_KEY, BTN_TR2, state->btn_r2 || (rt > 25));
        emit_event(vc->fd, EV_KEY, BTN_THUMBL, state->btn_l3);
        emit_event(vc->fd, EV_KEY, BTN_THUMBR, state->btn_r3);

        emit_event(vc->fd, EV_KEY, BTN_SELECT, state->btn_create);
        emit_event(vc->fd, EV_KEY, BTN_START, state->btn_options);
        emit_event(vc->fd, EV_KEY, BTN_MODE, state->btn_ps);

        int hat_x = (state->dpad_right ? 1 : 0) - (state->dpad_left ? 1 : 0);
        int hat_y = (state->dpad_down ? 1 : 0) - (state->dpad_up ? 1 : 0);
        emit_event(vc->fd, EV_ABS, ABS_HAT0X, hat_x);
        emit_event(vc->fd, EV_ABS, ABS_HAT0Y, hat_y);

        // DS4 raw sticks (0 - 255) where 0 is UP and 255 is DOWN
        int32_t lx = state->stick_lx;
        int32_t ly = state->stick_ly;
        int32_t rx = state->stick_rx;
        int32_t ry = state->stick_ry;

        emit_event(vc->fd, EV_ABS, ABS_X, lx);
        emit_event(vc->fd, EV_ABS, ABS_Y, ly);
        emit_event(vc->fd, EV_ABS, ABS_RX, rx);
        emit_event(vc->fd, EV_ABS, ABS_RY, ry);

        emit_event(vc->fd, EV_ABS, ABS_Z, lt);
        emit_event(vc->fd, EV_ABS, ABS_RZ, rt);

        emit_event(vc->fd, EV_SYN, SYN_REPORT, 0);
        return 0;
    }

    return -1;
}

void dsx_vcontroller_destroy_linux(dsx_vcontroller_t *vc)
{
    if (vc) {
        if (vc->fd >= 0) {
            ioctl(vc->fd, UI_DEV_DESTROY);
            close(vc->fd);
        }
        free(vc);
    }
}

#endif // __linux__
