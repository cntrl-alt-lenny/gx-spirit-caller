#include "../game/ov004_strings.h"
#include "ov004_wifi.h"

void Ov004_LeaveConnectionMenu(void) {
    u32 i;

    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsStepBarNotClosing() == 0) {
        return;
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        if (gOv004_ConnectionMenu->slots[i]) {
            Ov004_FreeSprite(gOv004_ConnectionMenu->slots[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (gOv004_ConnectionMenu->eraseButtons[i]) {
            Ov004_FreeSprite(gOv004_ConnectionMenu->eraseButtons[i]);
        }
    }

    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_ConnectionMenu->litPalettes);
    Ov004_LoadGraphics(gOv004_PathYbObjMainNcl5, GX_LoadOBJPltt);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);

    if (gOv004_ConnectionMenu->outcome == 2) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenTopMenu);
    } else {
        switch (gOv004_ConnectionMenuItem) {
        case 0:
        case 1:
        case 2:
            Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
            if (Ov004_GetProfile()->data.status == 0xff) {
                Ov004_SetScreen(Ov004_OpenSlotMenu);
            } else {
                Ov004_SetScreenArgs(0, 0);
                Ov004_SetSlotSettingsOrigin(0);
                Ov004_SetScreen(Ov004_OpenSlotSettings);
            }
            break;
        case 3:
            Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
            Ov004_SetScreen(Ov004_OpenUsbInsert);
            break;
        }
    }
    Ov004_FreeAndClear(&gOv004_ConnectionMenu);
}
