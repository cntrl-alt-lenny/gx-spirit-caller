#include "ov004_wifi.h"

int Ov004_GetSlotSettingsRow(int value) {
    int base = FX_DivS32(gOv004_SlotSettingsScroll, 0x1d);
    int i;

    for (i = 0; i < 4; i++, base++) {
        if (base == value) {
            return i;
        }
    }
    return -1;
}
