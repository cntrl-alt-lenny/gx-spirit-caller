#include "ov004_wifi.h"

void Ov004_HandleEraseQuestionAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case UI_BAR_LEFT:
        Ov004_PlaySound(UI_SOUND_BACK);
        Ov004_SetScreen(Ov004_CloseEraseQuestion);
        break;
    case UI_BAR_RIGHT:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_OpenSetupDialog(MSG_ERASE_ALL_ASK_AGAIN, 0, 1, -1, 0);
        Ov004_LockButtonBar();
        Ov004_SetScreen(Ov004_HandleEraseDialogAnswer);
        break;
    }
}
