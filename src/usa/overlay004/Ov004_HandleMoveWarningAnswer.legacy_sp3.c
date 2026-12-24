#include "ov004_wifi.h"

extern u8 gOv004_MoveWarningAnswer;

void Ov004_HandleMoveWarningAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        gOv004_MoveWarningAnswer = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseMoveWarning);
}
