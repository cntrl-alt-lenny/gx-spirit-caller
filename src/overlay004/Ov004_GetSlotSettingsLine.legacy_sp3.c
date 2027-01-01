#include "ov004_wifi.h"

int Ov004_GetSlotSettingsLine(int a) {
    int line = FX_DivS32(gOv004_SlotSettingsScroll, SLOT_ROW_HEIGHT);
    return line + a;
}
