#include "ov004_wifi.h"

void Ov004_RunSettingsSaved(void) {
    Ov004_ReadSettingsSavedInput();
    Ov004_UpdateSettingsSaved();
    if (Ov004_GetSetupDialogAnswer() != 0) {
        return;
    }
    Ov004_PlaySound(UI_SOUND_DECIDE);
    Ov004_CloseSetupDialog();
    Ov004_PlaySound(UI_SOUND_DECIDE);
    Ov004_SetScreen(Ov004_FadeOutSettingsSaved);
}
