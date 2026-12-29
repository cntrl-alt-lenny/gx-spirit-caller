#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_FadeOutMoveQuestion(void) {
    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    if (gOv004_MoveQuestionAnswer == 0) {
        Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_SCREEN_LAYERS, 8);
    Ov004_SetScreen(Ov004_AnswerMoveConsole);
}
