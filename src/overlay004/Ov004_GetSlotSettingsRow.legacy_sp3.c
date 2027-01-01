#include "ov004_wifi.h"

int Ov004_GetSlotSettingsRow(int value) {
    int base = FX_DivS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    int i;

    for (i = 0; i < SLOT_ROWS; i++, base++) {
        if (base == value) {
            return i;
        }
    }
    return -1;
}
