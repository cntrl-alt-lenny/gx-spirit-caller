#include "ov004_wifi.h"

extern u8 gOv004_AossFound;

void Ov004_LeaveAossSearch(void) {
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    if (gOv004_AossFound == 0) {
        if (Ov004_IsFading(UI_TOP)) {
            return;
        }
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }
    Ov004_EndAoss(gOv004_AossFound != 0);
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    if (gOv004_AossFound == 0) {
        Ov004_CloseTopMessage();
        Ov004_HideLayers(UI_TOP, UI_BG0);
    }
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_AossFound == 0) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenSlotMenu);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenAossDone);
    }
}
