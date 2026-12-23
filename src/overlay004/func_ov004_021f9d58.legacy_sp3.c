#include "ov004_wifi.h"
#include <nitro/wm_state.h>

/* Ends the search: stops the scan, waits for the callback that says so and
 * frees the work area. FALSE if the driver refused. */
BOOL func_ov004_021f9d58(void) {
    data_ov004_02293c40->state = USBAP_STOPPING;
    WM_ReadStatus(&data_ov004_02293c40->status);
    if (data_ov004_02293c40->status.state != 2) {
        if (WM_Reset(func_ov004_021f9c94) != WM_RESULT_OPERATING) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&data_ov004_02293c40->status);
        } while (data_ov004_02293c40->status.state != 2);
    }
    if (WM_End(func_ov004_021f9c94) != WM_RESULT_OPERATING) {
        return FALSE;
    }
    if (data_ov004_02293c40->task != 0) {
        func_ov004_02200aa0(0, data_ov004_02293c40->task);
    }
    while (data_ov004_02293c40->state != USBAP_STOPPED) {
    }
    func_ov004_021ff92c(&data_ov004_02293c40);
    return TRUE;
}
