#include "ov004_wifi.h"

extern u8 gOv004_MoveQuestionBroken;
extern u8 gOv004_MoveQuestionAnswer;

void Ov004_AnswerMoveConsole(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    if (gOv004_MoveQuestionBroken == 0 && gOv004_MoveQuestionAnswer == 1) {
        Ov004_AcceptMove();
    } else {
        Ov004_EndSettingsMove();
    }
    Ov004_SetScreen(Ov004_LeaveMoveQuestion);
}
