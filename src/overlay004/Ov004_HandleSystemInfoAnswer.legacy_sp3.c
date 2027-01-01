#include "ov004_wifi.h"

void Ov004_HandleSystemInfoAnswer(void) {
    if (Ov004_GetBarResult() != UI_BAR_LEFT) {
        return;
    }
    Ov004_PlaySound(UI_SOUND_BACK);
    Ov004_SetScreen(Ov004_CloseSystemInfo);
}
