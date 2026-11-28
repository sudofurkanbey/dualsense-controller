#if defined(_WIN32)

#include "dsx/virtual_controller.h"
#include <windows.h>
#include <stdlib.h>
#include <stdio.h>

/**
 * ViGEmClient API definitions for Windows builds.
 * When compiled with ViGEmClient SDK on Windows, links with ViGEmClient.lib.
 */
#ifdef DSX_HAVE_VIGEM
#include <ViGEm/Client.h>
#else
// Stub definitions for Windows environments where ViGEm headers are linked dynamically
typedef void* PVIGEM_CLIENT;
typedef void* PVIGEM_TARGET;
#endif

struct dsx_vcontroller {
    dsx_emu_mode_t mode;
    void *client;
    void *target;
};

dsx_vcontroller_t* dsx_vcontroller_create_win(dsx_emu_mode_t mode)
{
    dsx_vcontroller_t *vc = (dsx_vcontroller_t*)malloc(sizeof(dsx_vcontroller_t));
    if (!vc) return NULL;
    vc->mode = mode;
    vc->client = NULL;
    vc->target = NULL;

    // Windows ViGEm initialization logic
    // On Windows with ViGEmBus driver installed:
    // vc->client = vigem_alloc();
    // vigem_connect(vc->client);
    // if (mode == DSX_EMU_XBOX360) vc->target = vigem_target_x360_alloc();
    // else if (mode == DSX_EMU_DS4) vc->target = vigem_target_ds4_alloc();
    // vigem_target_add(vc->client, vc->target);

    return vc;
}

int dsx_vcontroller_update_win(dsx_vcontroller_t *vc, const dsx_controller_state_t *state)
{
    if (!vc || !state) return -1;

    // Windows XUSB_REPORT / DS4_REPORT translation logic
    // XUSB_REPORT report;
    // memset(&report, 0, sizeof(report));
    // if (state->btn_cross) report.wButtons |= XUSB_GAMEPAD_A;
    // if (state->btn_circle) report.wButtons |= XUSB_GAMEPAD_B;
    // if (state->btn_square) report.wButtons |= XUSB_GAMEPAD_X;
    // if (state->btn_triangle) report.wButtons |= XUSB_GAMEPAD_Y;
    // vigem_target_x360_update(vc->client, vc->target, report);

    return 0;
}

void dsx_vcontroller_destroy_win(dsx_vcontroller_t *vc)
{
    if (vc) {
        // vigem_target_remove(vc->client, vc->target);
        // vigem_target_free(vc->target);
        // vigem_disconnect(vc->client);
        // vigem_free(vc->client);
        free(vc);
    }
}

#endif // _WIN32
