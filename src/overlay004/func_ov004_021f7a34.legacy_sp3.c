/* func_ov004_021f7a34: collect the access points one wireless scan reported.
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

extern u8 data_ov004_02209888[];
extern const u8 data_ov004_0220988c[];

extern void func_020928cc(void *start, u32 size);
extern ElementList func_0209e19c(BssDesc *input);

void func_ov004_021f7a34(ScanCallback *result) {
    Network *found = data_ov004_02293c2c->found;
    int i;

    func_020928cc(data_ov004_02293c2c->scanBuf, 0x400);

    for (i = 0; i < result->bssCount; i++) {
        BssDesc *bss = result->bss[i];
        int slot;

        if (bss->ssid[0] == 0 || bss->gameInfoLength != 0) {
            continue;
        }

        for (slot = 0; slot < 20; slot++) {
            if (func_020a7440(bss->bssid, found[slot].bssid, 6) == 0) {
                break;
            }
        }
        if (slot == 20) {
            for (slot = 0; slot < 20; slot++) {
                if (func_020a7440(found[slot].bssid, data_ov004_0220988c, 6) == 0) {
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
            list = func_0209e19c(bss);
            count = list.count;
            for (j = 0; j < count; j++) {
                if (list.entries[j].type == 0x30) {
                    found[slot].security = 2;
                    break;
                }
                if (list.entries[j].type == 0xdd && list.entries[j].length >= 4 &&
                    func_020a7440(list.entries[j].data, data_ov004_02209888, 4) == 0) {
                    found[slot].security = 2;
                    break;
                }
            }
        }
    }
}
