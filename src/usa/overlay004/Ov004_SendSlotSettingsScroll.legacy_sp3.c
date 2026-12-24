#include "ov004_wifi.h"

extern u8 gOv004_SlotSettingsMapShifts[];

static inline void SetBg0Offset(int x, int y) {
    REG_BG0OFS = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

static inline void SetBg2Offset(int x, int y) {
    REG_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x01ff0000);
}

void Ov004_SendSlotSettingsScroll(UiTask *task, void *arg) {
    int line;
    int y;

    if (gOv004_SlotSettings->scrolled == 0) {
        return;
    }
    line = FX_DivS32(gOv004_SlotSettingsScroll, 29);
    y = FX_ModS32(gOv004_SlotSettingsScroll, 29) - 0x33;
    SetBg0Offset(0, y);
    SetBg2Offset(0, y + gOv004_SlotSettingsMapShifts[line]);
    gOv004_SlotSettings->scrolled = 0;
}
