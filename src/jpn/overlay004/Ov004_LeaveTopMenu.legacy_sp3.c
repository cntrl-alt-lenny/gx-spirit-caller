#include "ov004_wifi.h"

extern u8 gOv004_TopMenuChoice;
extern void *gOv004_TopMenuLitPalettes;

void Ov004_LeaveTopMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_TopMenuLitPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    switch (gOv004_TopMenuChoice) {
    case 0:
        Ov004_SetScreenEntry(UI_STEPS_OPEN, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
        break;
    case 1:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenOptionsMenu);
        break;
    }
}
