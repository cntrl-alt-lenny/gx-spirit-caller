#include "ov004_wifi.h"

extern int func_0209e788(void *status);

/* Ends the search: stops the scan, waits for the callback that says so and
 * frees the work area. FALSE if the driver refused. */
BOOL func_ov004_021f9d58(void) {
    data_ov004_02293c40->state = USBAP_STOPPING;
    func_0209e788(&data_ov004_02293c40->status);
    if (data_ov004_02293c40->status.state != 2) {
        if (func_0209f030(func_ov004_021f9c94) != WM_RESULT_OPERATING) {
            return FALSE;
        }
        do {
            func_0209e788(&data_ov004_02293c40->status);
        } while (data_ov004_02293c40->status.state != 2);
    }
    if (func_0209efe8(func_ov004_021f9c94) != WM_RESULT_OPERATING) {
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
