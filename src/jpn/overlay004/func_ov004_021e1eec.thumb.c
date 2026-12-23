#pragma thumb on
#include "ov004_warp.h"
/* Looks for the access point whose button was pressed: one that has opened its
 * network since the scan before, or a new open network named "******". */
int func_ov004_021e1eec(WarpAccessPointList *found, WarpAccessPointList *before, int *index) {
    int hit = 0;
    int result = 0;
    char name[0x22];
    char other[0x22];
    WarpAccessPoint *now = found->entries;
    WarpAccessPoint *old = before->entries;
    int isOpen;
    int wasOpen;
    u32 count;
    u32 length;
    u32 i;
    u32 j;
    for (i = 0; i < found->count; i++) {
        __builtin__clear(name, sizeof(name));
        func_020a7274(name, now->name, 0x20);
        name[now->nameLength] = 0;
        j = 0;
        count = before->count;
        if (j < count) {
            length = now->nameLength;
            do {
                if (length == 0 || length > 0x20) break;
                if (length == 1 && (now->name[0] == 0 || now->name[0] == ' ')) break;
                if (func_020a734c(name, old->name, func_020aace8(name)) == 0
                    && func_020a734c(&now->bssid, &old->bssid, 4) == 0
                    && now->encrypted != old->encrypted && now->encrypted == 0) {
                    hit = 1;
                    break;
                }
                old++;
                j++;
            } while (j < count);
        }
        if (hit) break;
        now++;
        old = before->entries;
    }
    if (hit == 0) {
        __builtin__clear(other, sizeof(other));
        isOpen = 0;
        wasOpen = 0;
        now = found->entries;
        old = before->entries;
        for (j = 0; j < before->count; j++) {
            func_020a7274(other, old->name, 0x20);
            other[old->nameLength] = 0;
            if (func_020a734c(other, data_ov004_0220a0f0, func_020aace8(data_ov004_0220a0f0)) == 0 && old->encrypted == 0) {
                wasOpen = 1;
                break;
            }
            old++;
        }
        for (i = 0; i < found->count; i++) {
            func_020a7274(other, now->name, 0x20);
            other[now->nameLength] = 0;
            if (func_020aace8(other) == func_020aace8(data_ov004_0220a0f0)
                && func_020a734c(other, data_ov004_0220a0f0, func_020aace8(data_ov004_0220a0f0)) == 0
                && now->encrypted == 0) {
                isOpen = 1;
                break;
            }
            now++;
        }
        if (isOpen && !wasOpen) hit = 1;
    }
    if (hit) {
        *index = i;
        result = 1;
    }
    return result;
}
