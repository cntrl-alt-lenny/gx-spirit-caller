#include "ov004_wifi.h"
#include <nitro/wm_state.h>

/* Ends the search: stops the scan, waits for the callback that says so and
 * frees the work area. FALSE if the driver refused. */
BOOL Ov004_StopUsbSearch(void) {
    gOv004_UsbSearch->state = USBAP_STOPPING;
    WM_ReadStatus(&gOv004_UsbSearch->status);
    if (gOv004_UsbSearch->status.state != 2) {
        if (WM_Reset((void (*)(union WmEvent *))Ov004_HandleUsbScan) != RADIO_ACCEPTED) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&gOv004_UsbSearch->status);
        } while (gOv004_UsbSearch->status.state != 2);
    }
    if (WM_End(Ov004_HandleUsbScan) != RADIO_ACCEPTED) {
        return FALSE;
    }
    if (gOv004_UsbSearch->task != 0) {
        Ov004_RemoveTaskNow(UI_TASKS_FRAME, gOv004_UsbSearch->task);
    }
    while (gOv004_UsbSearch->state != USBAP_STOPPED) {
    }
    Ov004_FreeAndClear(&gOv004_UsbSearch);
    return TRUE;
}
