#include "ov004_wifi.h"
#include <nitro/os_cache.h>


/* Looks for a known connector whose registration bit is now set and was clear in the initial
 * list. */
void Ov004_DetectUsbRegistration(ScanResults *scan) {
    int count;
    ScannedNetwork *bss;
    int i;
    int j;

    if (gOv004_UsbSearch->found) {
        if (gOv004_UsbSearch->callback) {
            gOv004_UsbSearch->callback(gOv004_UsbSearch->found);
        }
        return;
    }
    DC_InvalidateRange(gOv004_UsbSearch->scanMemory, sizeof(gOv004_UsbSearch->scanMemory));
    count = scan->networkCount;
    for (i = 0; i < count; i++) {
        bss = scan->networks[i];
        if (memcmp(bss->networkName, gOv004_UsbConnectorName.values, 8) == 0 &&
            (bss->networkName[9] & 1)) {
            for (j = 0; j < USBAP_MAX; j++) {
                if (memcmp(bss->address, gOv004_UsbSearch->aps[j].mac, USBAP_MAC_LENGTH) == 0) {
                    if (gOv004_UsbSearch->aps[j].registered) {
                        break;
                    }
                    if (gOv004_UsbSearch->callback == 0) {
                        gOv004_UsbSearch->found = 1;
                        return;
                    }
                    gOv004_UsbSearch->callback(1);
                    return;
                }
            }
        }
    }
}
