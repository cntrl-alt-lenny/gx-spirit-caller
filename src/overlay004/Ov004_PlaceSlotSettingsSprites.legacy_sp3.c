#include "ov004_wifi.h"

/* Move the sprites of the manual connection settings screen to match the scroll position. The five
 * row sprites follow the list, the logo shows only while the first line is visible, and the two
 * sprites for lines 2 and 6 are moved off screen when their line is scrolled away. */
void Ov004_PlaceSlotSettingsSprites(void) {
    int line = FX_DivS32(gOv004_SlotSettingsScroll, 29);
    int top = 0x34 - FX_ModS32(gOv004_SlotSettingsScroll, 29);
    int rowY;
    int i;
    int x;
    int y;

    if (gOv004_SlotSettings->logo != 0) {
        if (line == 0) {
            x = 0x26;
        } else {
            x = 0x100;
        }
        UiOam_SetPosition(gOv004_SlotSettings->logo, x, top);
    }

    rowY = top;
    for (i = 0; i < 5; i++) {
        UiOam_GetPosition(gOv004_SlotSettings->frames[i], (u32 *)&x, (u32 *)&y);
        UiOam_SetPosition(gOv004_SlotSettings->frames[i], x, rowY);
        rowY += 29;
    }

    if (line <= 2) {
        UiOam_GetPosition(gOv004_SlotSettings->frames[5], (u32 *)&x, (u32 *)&y);
        UiOam_SetPosition(gOv004_SlotSettings->frames[5], x, top + (2 - line) * 29);
    } else {
        UiOam_SetPosition(gOv004_SlotSettings->frames[5], 0x100, 0);
    }

    if (line >= 2 && line <= 6) {
        UiOam_GetPosition(gOv004_SlotSettings->frames[6], (u32 *)&x, (u32 *)&y);
        UiOam_SetPosition(gOv004_SlotSettings->frames[6], x, top + (6 - line) * 29);
    } else {
        UiOam_SetPosition(gOv004_SlotSettings->frames[6], 0x100, 0);
    }

    gOv004_SlotSettings->scrolled = 1;
}
