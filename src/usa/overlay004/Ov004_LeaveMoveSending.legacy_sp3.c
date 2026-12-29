#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveMoveSending(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsMoveEnded() == 0) {
        return;
    }
    Ov004_HideSignalIcon();
    Ov004_HideWaitIcon();
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
    if (gOv004_MoveSendingResult == 0) {
        Ov004_SetScreen(Ov004_OpenMoveFailed);
    } else if (gOv004_MoveSendingResult == 2) {
        Ov004_SetScreen(Ov004_OpenMoveRefused);
    } else {
        Ov004_SetScreen(Ov004_OpenMoveDone);
    }
}
