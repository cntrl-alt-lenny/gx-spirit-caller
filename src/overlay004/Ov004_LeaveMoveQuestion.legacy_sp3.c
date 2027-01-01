#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_LeaveMoveQuestion(void) {
    if (gOv004_MoveQuestionBroken != 0 || gOv004_MoveQuestionAnswer == 0) {
        if (Ov004_IsMoveEnded() == 0) {
            return;
        }
    }
    Ov004_FreeDisplayCanvas(UI_BOTTOM);
    Ov004_HideLayers(UI_BOTTOM, UI_SCREEN_LAYERS);
    if (gOv004_MoveQuestionAnswer == 0) {
        Ov004_CloseTopMessage();
        Ov004_HideLayers(UI_TOP, UI_BG0);
    }
    Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
    if (gOv004_MoveQuestionBroken != 0) {
        Ov004_SetScreen(Ov004_OpenMoveFailed);
        return;
    }
    if (gOv004_MoveQuestionAnswer == 0) {
        Ov004_HideLayers(UI_TOP, UI_BG0);
        Ov004_SetScreen(Ov004_OpenOptionsMenu);
        return;
    }
    Ov004_SetScreen(Ov004_OpenMoveSending);
}
