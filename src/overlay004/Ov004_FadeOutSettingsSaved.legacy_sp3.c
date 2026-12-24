#include "ov004_wifi.h"

void Ov004_FadeOutSettingsSaved(void) {
    if (Ov004_IsSetupDialogOpen() != 0) {
        return;
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_SetScreen(Ov004_LeaveSettingsSaved);
}
