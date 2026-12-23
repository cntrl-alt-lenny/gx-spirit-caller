#include "ov004_setup_usbap.h"

/* One access point found by a scan. */
typedef struct {
    u16 length;
    u16 rssi;
    u8 bssid[USBAP_MAC_LENGTH];
    u16 ssidLength;
    u8 ssid[32];
} BssDesc;

/* What the wireless driver hands to the callback of a scan. */
typedef struct {
    u16 apiId;
    u16 errorCode;
    u16 commandId;
    u16 commandResult;
    u16 state;
    u16 channel;
    u16 reserved;
    u16 bssCount;
    BssDesc *bss[16];
} ScanCallback;

extern const u8 data_ov004_02209918[];

extern void func_020928cc(void *start, u32 size);

/* Looks through the access points of one scan for a USB Connector that waits
 * for a console and is not registered yet. */
void func_ov004_021f99c0(ScanCallback *scan) {
    int count;
    BssDesc *bss;
    int i;
    int j;

    if (data_ov004_02293c40->found) {
        if (data_ov004_02293c40->callback) {
            data_ov004_02293c40->callback(data_ov004_02293c40->found);
        }
        return;
    }
    func_020928cc(data_ov004_02293c40->scanBuffer, sizeof(data_ov004_02293c40->scanBuffer));
    count = scan->bssCount;
    for (i = 0; i < count; i++) {
        bss = scan->bss[i];
        if (func_020a7440(bss->ssid, data_ov004_02209918, 8) == 0 && (bss->ssid[9] & 1)) {
            for (j = 0; j < USBAP_MAX; j++) {
                if (func_020a7440(bss->bssid, data_ov004_02293c40->aps[j].mac, USBAP_MAC_LENGTH) == 0) {
                    if (data_ov004_02293c40->aps[j].registered) {
                        break;
                    }
                    if (data_ov004_02293c40->callback == 0) {
                        data_ov004_02293c40->found = 1;
                        return;
                    }
                    data_ov004_02293c40->callback(1);
                    return;
                }
            }
        }
    }
}
