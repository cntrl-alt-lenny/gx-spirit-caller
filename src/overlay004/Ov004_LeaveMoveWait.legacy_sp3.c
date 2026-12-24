#include "ov004_wifi.h"

extern u8 gOv004_MoveWaitResult;

void Ov004_LeaveMoveWait(void) {
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    if (gOv004_MoveWaitResult == 0) {
        if (Ov004_IsFading(UI_TOP)) {
            return;
        }
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }
    if (gOv004_MoveWaitResult == 0) {
        if (Ov004_IsMoveEnded() == 0) {
            return;
        }
    }
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    if (gOv004_MoveWaitResult == 0) {
        Ov004_CloseTopMessage();
        Ov004_HideLayers(UI_TOP, UI_BG0);
    }
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_MoveWaitResult == 0) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenOptionsMenu);
    } else if (gOv004_MoveWaitResult == 2) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenMoveFailed);
    } else {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenMoveQuestion);
    }
}
