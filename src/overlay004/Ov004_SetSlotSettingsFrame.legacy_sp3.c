#include "ov004_wifi.h"

extern const UiArea gOv004_SlotSettingsItemArea;
extern const UiArea gOv004_SlotSettingsNoArea;
extern const UiArea gOv004_SlotSettingsYesArea;
extern const u8 gOv004_SlotSettingsFrameCells[][3];

void Ov004_SetSlotSettingsFrame(int a, int b, int c) {
    u16 xs[5] = { gOv004_SlotSettingsItemArea.x, gOv004_SlotSettingsYesArea.x,
                 gOv004_SlotSettingsYesArea.x,
                   gOv004_SlotSettingsNoArea.x, gOv004_SlotSettingsNoArea.x };
    UiOam **p = &gOv004_SlotSettings->frames[c];

    if (a == 1 || a == 2) {
        if (Ov004_GetSlotSettingsLine(c) == 2) {
            p = &gOv004_SlotSettings->frames[5];
        } else {
            p = &gOv004_SlotSettings->frames[6];
        }
    }
    if (gOv004_SlotSettingsFrameCells[a][b]) {
        Ov004_CopyCell(UI_BOTTOM, gOv004_SlotSettingsFrameCells[a][b], *p);
        UiOam_SetPosition(*p, xs[a], 0);
        UiOam_SetPriority(*p, 3);
    } else {
        UiOam_SetPosition(*p, 0x100, 0);
    }
}
