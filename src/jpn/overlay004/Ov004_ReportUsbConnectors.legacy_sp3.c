#include "ov004_wifi.h"
#include <nitro/os_time.h>

#define MS_TO_TICKS(ms) ((u64)(33514 * (ms) / 64))

extern const u8 gOv004_NoUsbConnectorMac[];

/* Ends the search three seconds after it began and reports what was heard:
 * 0 no connector, 1 only registered ones, 2 registered and new ones. If only
 * new ones were heard, nothing is reported. */
void Ov004_ReportUsbConnectors(UiTask *task, void *arg) {
    int i;
    BOOL registered;
    BOOL free;
    u64 now = OS_GetTick();

    if (now < gOv004_UsbSearch->scanStart + MS_TO_TICKS(3000)) {
        return;
    }
    free = FALSE;
    registered = FALSE;
    for (i = 0; i < USBAP_MAX; i++) {
        if (memcmp(gOv004_UsbSearch->aps[i].mac, gOv004_NoUsbConnectorMac, USBAP_MAC_LENGTH) != 0) {
            if (gOv004_UsbSearch->aps[i].registered) {
                registered = TRUE;
            } else {
                free = TRUE;
            }
        }
    }
    if (registered && free) {
        if (gOv004_UsbSearch->callback) {
            gOv004_UsbSearch->callback(2);
        }
    } else if (registered) {
        if (gOv004_UsbSearch->callback) {
            gOv004_UsbSearch->callback(1);
        }
    } else if (!free) {
        if (gOv004_UsbSearch->callback) {
            gOv004_UsbSearch->callback(0);
        }
    }
    gOv004_UsbSearch->task = 0;
    gOv004_UsbSearch->closed = 1;
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
