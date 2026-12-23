/* func_ov004_021f77d4: collect the access points one wireless scan reported.
 * Each one that shows a name and is not another console's network is stored in
 * the list of up to 20, over its earlier entry when it was already seen, with
 * its signal level and the kind of security it uses. */

#include "ov004_wifi.h"

typedef struct {
    u8 type;
    u8 length;
    u8 *data;
} Element;

typedef struct {
    u8 count;
    Element entries[16];
} ElementList;

extern u8 data_ov004_02209628[];
extern const u8 data_ov004_0220962c[];

extern void func_020927e4(void *start, u32 size);
extern ElementList func_0209e0a8(BssDesc *input);

void func_ov004_021f77d4(ScanCallback *result) {
    Network *found = data_ov004_022939cc->found;
    int i;

    func_020927e4(data_ov004_022939cc->scanBuf, 0x400);

    for (i = 0; i < result->bssCount; i++) {
        BssDesc *bss = result->bss[i];
        int slot;

        if (bss->ssid[0] == 0 || bss->gameInfoLength != 0) {
            continue;
        }

        for (slot = 0; slot < 20; slot++) {
            if (func_020a734c(bss->bssid, found[slot].bssid, 6) == 0) {
                break;
            }
        }
        if (slot == 20) {
            for (slot = 0; slot < 20; slot++) {
                if (func_020a734c(found[slot].bssid, data_ov004_0220962c, 6) == 0) {
                    break;
                }
            }
            if (slot == 20) {
                return;
            }
        }

        func_02094688(bss->bssid, found[slot].bssid, 6);
        func_02094688(bss->ssid, found[slot].ssid, 0x20);
        found[slot].linkLevel = result->linkLevel[i];

        if (!(bss->capability & 0x10)) {
            found[slot].security = 0;
        } else {
            ElementList list;
            int j;
            int count;

            found[slot].security = 1;
            list = func_0209e0a8(bss);
            count = list.count;
            for (j = 0; j < count; j++) {
                if (list.entries[j].type == 0x30) {
                    found[slot].security = 2;
                    break;
                }
                if (list.entries[j].type == 0xdd && list.entries[j].length >= 4 &&
                    func_020a734c(list.entries[j].data, data_ov004_02209628, 4) == 0) {
                    found[slot].security = 2;
                    break;
                }
            }
        }
    }
}
