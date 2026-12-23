#include "ov004_wifi.h"
#include <nitro/wm_state.h>

/* Ends the search: stops the scan, waits for the callback that says so and
 * frees the work area. FALSE if the driver refused. */
BOOL func_ov004_021f9af8(void) {
    data_ov004_022939e0->state = USBAP_STOPPING;
    WM_ReadStatus(&data_ov004_022939e0->status);
    if (data_ov004_022939e0->status.state != 2) {
        if (WM_Reset(func_ov004_021f9a34) != WM_RESULT_OPERATING) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&data_ov004_022939e0->status);
        } while (data_ov004_022939e0->status.state != 2);
    }
    if (WM_End(func_ov004_021f9a34) != WM_RESULT_OPERATING) {
        return FALSE;
    }
    if (data_ov004_022939e0->task != 0) {
        func_ov004_02200840(0, data_ov004_022939e0->task);
    }
    while (data_ov004_022939e0->state != USBAP_STOPPED) {
    }
    func_ov004_021ff6cc(&data_ov004_022939e0);
    return TRUE;
}
