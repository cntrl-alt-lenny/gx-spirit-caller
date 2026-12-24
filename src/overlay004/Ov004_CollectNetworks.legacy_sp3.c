#include "ov004_wifi.h"
#include <nitro/os_cache.h>

typedef struct {
    u8 type;
    u8 length;
    u8 *data;
} Element;

typedef struct {
    u8 count;
    Element entries[16];
} ElementList;

extern u8 gOv004_WpaElementStart[];
extern const u8 gOv004_NoNetworkMac[];

extern ElementList WM_GetOtherElements(ScannedNetwork *input);

/* Collect the access points one wireless scan reported. Each one that shows a name and is not
 * another console's network is stored in the list of up to 20, over its earlier entry when it was
 * already seen, with its signal level and the kind of security it uses. */
void Ov004_CollectNetworks(ScanResults *result) {
    Network *found = gOv004_NetworkSearch->found;
    int i;

    DC_InvalidateRange(gOv004_NetworkSearch->scanMemory, 0x400);

    for (i = 0; i < result->networkCount; i++) {
        ScannedNetwork *bss = result->networks[i];
        int slot;

        if (bss->networkName[0] == 0 || bss->gameBytes != 0) {
            continue;
        }

        for (slot = 0; slot < 20; slot++) {
            if (memcmp(bss->address, found[slot].bssid, 6) == 0) {
                break;
            }
        }
        if (slot == 20) {
            for (slot = 0; slot < 20; slot++) {
                if (memcmp(found[slot].bssid, gOv004_NoNetworkMac, 6) == 0) {
                    break;
                }
            }
            if (slot == 20) {
                return;
            }
        }

        func_02094688(bss->address, found[slot].bssid, 6);
        func_02094688(bss->networkName, found[slot].ssid, 0x20);
        found[slot].linkLevel = result->signal[i];

        if (!(bss->flags & 0x10)) {
            found[slot].security = 0;
        } else {
            ElementList list;
            int j;
            int count;

            found[slot].security = 1;
            list = WM_GetOtherElements(bss);
            count = list.count;
            for (j = 0; j < count; j++) {
                if (list.entries[j].type == 0x30) {
                    found[slot].security = 2;
                    break;
                }
                if (list.entries[j].type == 0xdd && list.entries[j].length >= 4 &&
                    memcmp(list.entries[j].data, gOv004_WpaElementStart, 4) == 0) {
                    found[slot].security = 2;
                    break;
                }
            }
        }
    }
}
