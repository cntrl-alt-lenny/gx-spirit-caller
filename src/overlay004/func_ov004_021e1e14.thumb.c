#pragma thumb on
#include "ov004_warp.h"
/* Scans until the access point has opened its network, up to 30 times. Returns 1, or
 * the error below 0. */
int func_ov004_021e1e14(void) {
    int tries;
    int i;
    int n;                  /* the entry to fill, then an answer: two variables would not match */
    int size;
    WarpAccessPointList *found;
    WarpAccessPointList *before = 0;
    int result = -1;
    int index = 0;
    int running;
    int count;
    int message;
    int networks;
    WMBssDesc *desc;
    WarpAccessPoint *entry;
    char text[0x20];
    OSAlarm alarm;
    size = data_ov004_02292600 * sizeof(WarpAccessPoint) + sizeof(WarpAccessPointList);
    found = func_ov004_021df400(1, size);
    if (found == 0) goto end;
    before = func_ov004_021df400(1, size);
    if (before == 0) goto end;
    for (tries = 0; tries < 30 && data_ov004_022925a0 == 0; tries++) {
        if (func_ov004_021df42c() >= data_ov004_0220a348) break;
        if (func_ov004_021e2938(0, 0, 0, 0x30bffe) == 0) {
            result = -2;
            goto end;
        }
        func_0209360c(&alarm);
        func_02093454(&alarm, MS_TO_TICKS(2000), func_ov004_021e25b8, (void *)19);
        running = 1;
        count = 0;
        do {
            func_02091768(10);
            if (func_ov004_021df42c() >= data_ov004_0220a348) break;
            if (data_ov004_022925a0 != 0) break;
            while ((message = func_ov004_021e2600()) != 0) {
                switch (message) {
                case 19:
                    running = 0;
                    break;
                case 5:
                    networks = func_ov004_021e2a44(data_ov004_022925ec, data_ov004_02292600);
                    if (networks > count) {
                        count = networks;
                        func_020933bc(&alarm);
                        func_02093454(&alarm, MS_TO_TICKS(2000), func_ov004_021e25b8, (void *)19);
                    }
                    break;
                case 10:
                    running = 0;
                    break;
                case 4:
                case 8:
                case 18:
                    break;
                /* These end it like any other; they are listed for the jump table. */
                case 12:
                case 13:
                default:
                    running = 0;
                    break;
                }
            }
        } while (running);
        func_020933bc(&alarm);
        while (func_ov004_021e2600() != 0) {
        }
        if (data_ov004_022925a0 != 0) break;
        n = 0;
        if (count >= data_ov004_02292600) {
            result = -6;
            goto end;
        }
        for (i = 0, desc = data_ov004_022925ec; i < count; i++, desc++) {
            func_020a7368(found->entries[n].name, desc->name, 0x20);
            found->entries[n].nameLength = desc->nameLength;
            found->entries[n].name[desc->nameLength] = 0;
            found->entries[n].encrypted = (desc->capabilities & 0x10) ? 1 : 0;
            __memcpy(&found->entries[n].bssid, desc->bssid, sizeof(WarpMac));
            n++;
        }
        found->count = count;
        if (data_ov004_022925c8 != 1) {
            n = func_ov004_021e2100(found, before, &index);
            if (n != 0) {
                entry = &found->entries[index];
                data_ov004_022925a8 = index;
                func_020aadf8(data_ov004_022926a4, (char *)entry->name);
                __memcpy(&data_ov004_0229261c, &entry->bssid, sizeof(data_ov004_0229261c));
                func_ov004_021df374(text, &data_ov004_0229261c);
                break;
            }
        }
        func_020a7368(before, found, size);
        data_ov004_022925c8 = 2;
        func_ov004_021df114();
    }
    if (tries >= 30 || func_ov004_021df42c() > data_ov004_0220a348) {
        result = -3;
    } else if (data_ov004_022925a0 != 0) {
        result = -8;
    } else {
        result = 1;
    }
end:
    if (found != 0) func_ov004_021df3ec(found);
    if (before != 0) func_ov004_021df3ec(before);
    return result;
}
