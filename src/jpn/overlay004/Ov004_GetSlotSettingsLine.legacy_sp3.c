#include "ov004_wifi.h"

int Ov004_GetSlotSettingsLine(int a) {
    int line = FX_DivS32(gOv004_SlotSettingsScroll, 0x1d);
    return line + a;
}
