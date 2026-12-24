#include "ov004_wifi.h"

extern s8 gOv004_SlotMenuItem;      /* entry the cursor is on */
extern u8 gOv004_SlotMenuChosen;      /* whether one was chosen */
extern void *gOv004_SlotMenuLitPalettes;   /* the menu's palette */

/* Leaves the connection's menu for the chosen screen once it has faded out. */
void Ov004_LeaveSlotMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    if (!Ov004_IsButtonBarNotClosing()) {
        return;
    }
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_SlotMenuLitPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    if (!gOv004_SlotMenuChosen) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
        return;
    }
    switch (gOv004_SlotMenuItem) {
    case 0:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenAccessPointSearch);
        break;
    case 1:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenAossSearch);
        break;
    case 2:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenWarpStep1);
        break;
    case 3:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreenArgs(0, 0);
        Ov004_SetSlotSettingsOrigin(1);
        Ov004_SetScreen(Ov004_OpenSlotSettings);
        break;
    }
}
