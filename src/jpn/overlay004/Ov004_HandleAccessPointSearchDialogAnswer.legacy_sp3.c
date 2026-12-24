#include "ov004_wifi.h"

void Ov004_HandleAccessPointSearchDialogAnswer(void) {
    if (Ov004_GetSetupDialogAnswer() != 0) {
        return;
    }
    Ov004_PlaySound(UI_SOUND_DECIDE);
    Ov004_CloseSetupDialog();
    Ov004_SetScreen(Ov004_WaitForAccessPointSearchDialogClosed);
}
