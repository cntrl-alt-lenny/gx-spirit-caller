#include "ov004_wifi.h"

extern u8 gOv004_OptionsMenuChoice;
extern u8 gOv004_OptionsMenuChosen;
extern void *gOv004_OptionsMenuLitPalettes;
extern UiOam *gOv004_OptionsMenuPicture;

void Ov004_LeaveOptionsMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }

    Ov004_FreeOamEntry(gOv004_OptionsMenuPicture);
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_OptionsMenuLitPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);

    if (gOv004_OptionsMenuChosen == 0) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenTopMenu);
        return;
    }
    switch (gOv004_OptionsMenuChoice) {
    case 0:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenSystemInfo);
        break;
    case 1:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenEraseQuestion);
        break;
    case 2:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenMoveWarning);
        break;
    }
}
