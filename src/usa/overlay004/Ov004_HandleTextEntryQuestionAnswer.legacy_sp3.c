#include "ov004_wifi.h"

void Ov004_HandleTextEntryQuestionAnswer(void) {
    gOv004_TextEntry->outcome = Ov004_GetSetupDialogAnswer();
    switch (gOv004_TextEntry->outcome) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_CONFIRM);
        break;
    default:
        return;
    }
    Ov004_CloseSetupDialog();
    Ov004_SetScreen(Ov004_FinishTextEntryQuestion);
}
