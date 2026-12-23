#include "ov004_wifi.h"

extern int func_0209e694(void *status);

/* Ends the search: stops the scan, waits for the callback that says so and
 * frees the work area. FALSE if the driver refused. */
BOOL func_ov004_021f9af8(void) {
    data_ov004_022939e0->state = USBAP_STOPPING;
    func_0209e694(&data_ov004_022939e0->status);
    if (data_ov004_022939e0->status.state != 2) {
        if (func_0209ef3c(func_ov004_021f9a34) != WM_RESULT_OPERATING) {
            return FALSE;
        }
        do {
            func_0209e694(&data_ov004_022939e0->status);
        } while (data_ov004_022939e0->status.state != 2);
    }
    if (func_0209eef4(func_ov004_021f9a34) != WM_RESULT_OPERATING) {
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
