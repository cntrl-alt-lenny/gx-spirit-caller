#include "ov004_wifi.h"

extern u8 gOv004_EraseQuestionAnswer;

void Ov004_HandleEraseDialogAnswer(void) {
    switch (Ov004_GetSetupDialogAnswer()) {
    case 1:
        Ov004_PlaySound(UI_SOUND_CONFIRM);
        gOv004_EraseQuestionAnswer = 1;
        break;
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    default:
        return;
    }
    Ov004_CloseSetupDialog();
    Ov004_SetScreen(Ov004_WaitForEraseDialogClosed);
}
