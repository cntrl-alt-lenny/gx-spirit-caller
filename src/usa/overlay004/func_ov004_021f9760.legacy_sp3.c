#include "ov004_wifi.h"

extern const u8 data_ov004_022096b8[];

extern void func_020927e4(void *start, u32 size);

/* Looks through the access points of one scan for a USB Connector that waits
 * for a console and is not registered yet. */
void func_ov004_021f9760(ScanCallback *scan) {
    int count;
    BssDesc *bss;
    int i;
    int j;

    if (data_ov004_022939e0->found) {
        if (data_ov004_022939e0->callback) {
            data_ov004_022939e0->callback(data_ov004_022939e0->found);
        }
        return;
    }
    func_020927e4(data_ov004_022939e0->scanBuffer, sizeof(data_ov004_022939e0->scanBuffer));
    count = scan->bssCount;
    for (i = 0; i < count; i++) {
        bss = scan->bss[i];
        if (func_020a734c(bss->ssid, data_ov004_022096b8, 8) == 0 && (bss->ssid[9] & 1)) {
            for (j = 0; j < USBAP_MAX; j++) {
                if (func_020a734c(bss->bssid, data_ov004_022939e0->aps[j].mac, USBAP_MAC_LENGTH) == 0) {
                    if (data_ov004_022939e0->aps[j].registered) {
                        break;
                    }
                    if (data_ov004_022939e0->callback == 0) {
                        data_ov004_022939e0->found = 1;
                        return;
                    }
                    data_ov004_022939e0->callback(1);
                    return;
                }
            }
        }
    }
}
