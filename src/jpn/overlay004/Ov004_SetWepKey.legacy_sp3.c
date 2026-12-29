#include "../game/ov004_profile.h"
#include "ov004_wifi.h"

void Ov004_SetWepKey(const void *text) {
    const u8 *key = text;
    u8 *dst;
    int i;
    int length;

    MI_CpuFill8(gOv004_Settings->current.data.wepKeys, 0, 0x10);
    length = Ov004_GetBoundedLength(key, 0x20);
    switch (length) {
    case 0:
    case 10:
    case 26:
    case 32:
        gOv004_Settings->current.data.wepFormat = 0;
        dst = gOv004_Settings->current.data.wepKeys[0];
        for (i = 0; i < length; i += 2, dst++) {
            int high = Ov004_ParseHexDigit(key[i]);
            int low = Ov004_ParseHexDigit(key[i + 1]);
            *dst = (high << 4) + low;
        }
        break;
    default:
        gOv004_Settings->current.data.wepFormat = 1;
        MI_CpuCopyBytes(key, gOv004_Settings->current.data.wepKeys, 0x10);
        break;
    }

    switch (length) {
    case 0:
        gOv004_Settings->current.data.wepMode = 0;
        break;
    case 5:
    case 10:
        gOv004_Settings->current.data.wepMode = 1;
        break;
    case 13:
    case 26:
        gOv004_Settings->current.data.wepMode = 2;
        break;
    default:
        gOv004_Settings->current.data.wepMode = 3;
        break;
    }
}
