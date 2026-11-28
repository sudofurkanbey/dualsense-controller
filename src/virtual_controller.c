#include "dsx/virtual_controller.h"
#include <stdlib.h>

#if defined(__linux__)
extern dsx_vcontroller_t* dsx_vcontroller_create_linux(dsx_emu_mode_t mode);
extern int dsx_vcontroller_update_linux(dsx_vcontroller_t *vc, const dsx_controller_state_t *state);
extern void dsx_vcontroller_destroy_linux(dsx_vcontroller_t *vc);
#elif defined(_WIN32)
extern dsx_vcontroller_t* dsx_vcontroller_create_win(dsx_emu_mode_t mode);
extern int dsx_vcontroller_update_win(dsx_vcontroller_t *vc, const dsx_controller_state_t *state);
extern void dsx_vcontroller_destroy_win(dsx_vcontroller_t *vc);
#endif

dsx_vcontroller_t* dsx_vcontroller_create(dsx_emu_mode_t mode)
{
    if (mode == DSX_EMU_NONE) return NULL;

#if defined(__linux__)
    return dsx_vcontroller_create_linux(mode);
#elif defined(_WIN32)
    return dsx_vcontroller_create_win(mode);
#else
    return NULL;
#endif
}

int dsx_vcontroller_update(dsx_vcontroller_t *vc, const dsx_controller_state_t *state)
{
    if (!vc || !state) return -1;

#if defined(__linux__)
    return dsx_vcontroller_update_linux(vc, state);
#elif defined(_WIN32)
    return dsx_vcontroller_update_win(vc, state);
#else
    return -1;
#endif
}

void dsx_vcontroller_destroy(dsx_vcontroller_t *vc)
{
    if (!vc) return;

#if defined(__linux__)
    dsx_vcontroller_destroy_linux(vc);
#elif defined(_WIN32)
    dsx_vcontroller_destroy_win(vc);
#else
    free(vc);
#endif
}

dsx_emu_mode_t dsx_vcontroller_get_mode(const dsx_vcontroller_t *vc)
{
    if (!vc) return DSX_EMU_NONE;
    // In our struct, the second member in linux or first in win is mode, but we can also store mode uniformly.
    // Both linux and win structs define `mode` as dsx_emu_mode_t.
    typedef struct { int fd_or_dummy; dsx_emu_mode_t mode; } generic_vc_t;
    // Or we can just read mode directly:
    return ((generic_vc_t*)vc)->mode;
}

const char* dsx_vcontroller_get_mode_name(dsx_emu_mode_t mode)
{
    switch (mode) {
        case DSX_EMU_XBOX360:
            return "Xbox 360 (XInput)";
        case DSX_EMU_DS4:
            return "DualShock 4 (DirectInput)";
        default:
            return "Native DualSense";
    }
}
