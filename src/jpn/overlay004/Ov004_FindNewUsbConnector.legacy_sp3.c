#include "ov004_wifi.h"
#include <nitro/os_cache.h>

extern const u8 gOv004_UsbConnectorName[];

/* Looks through the access points of one scan for a USB Connector that waits
 * for a console and is not registered yet. */
void Ov004_FindNewUsbConnector(ScanResults *scan) {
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
        if (memcmp(bss->networkName, gOv004_UsbConnectorName, 8) == 0 &&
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
