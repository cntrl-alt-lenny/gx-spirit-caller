#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_RunMoveQuestion(void) {
    Ov004_ReadMoveQuestionInput();
    Ov004_UpdateMoveQuestion();
    switch (Ov004_GetSetupDialogAnswer()) {
    case 0:
        gOv004_MoveQuestionAnswer = 0;
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        gOv004_MoveQuestionAnswer = 1;
        Ov004_PlaySound(UI_SOUND_CONFIRM);
        break;
    default:
        return;
    }
    Ov004_SetMoveCallback(0);
    Ov004_CloseSetupDialog();
    Ov004_SetScreen(Ov004_FadeOutMoveQuestion);
}
