#ifndef DSX_VIRTUAL_CONTROLLER_H
#define DSX_VIRTUAL_CONTROLLER_H

#include <stdint.h>
#include <stdbool.h>
#include "dsx/dualsense.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    DSX_EMU_NONE = 0,
    DSX_EMU_XBOX360 = 1,
    DSX_EMU_DS4 = 2
} dsx_emu_mode_t;

typedef struct dsx_vcontroller dsx_vcontroller_t;

/**
 * Creates a virtual gamepad on the operating system.
 * Linux: Uses kernel /dev/uinput (Zero third-party driver needed).
 * Windows: Uses Nefarius ViGEmClient (Industry standard for virtual X360/DS4).
 */
dsx_vcontroller_t* dsx_vcontroller_create(dsx_emu_mode_t mode);

/**
 * Updates the virtual gamepad inputs from the physical DualSense state.
 * Called at 1000Hz for zero-latency response.
 */
int dsx_vcontroller_update(dsx_vcontroller_t *vc, const dsx_controller_state_t *state);

/**
 * Destroys the virtual gamepad and unregisters it from the operating system.
 */
void dsx_vcontroller_destroy(dsx_vcontroller_t *vc);

/**
 * Returns current emulation mode.
 */
dsx_emu_mode_t dsx_vcontroller_get_mode(const dsx_vcontroller_t *vc);

/**
 * Human-readable name of emulation mode.
 */
const char* dsx_vcontroller_get_mode_name(dsx_emu_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif // DSX_VIRTUAL_CONTROLLER_H
