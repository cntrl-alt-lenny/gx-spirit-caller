#include "ov004_wifi.h"

void Ov004_HandleTestFailedAnswer(void) {
    if (Ov004_GetBarResult() != 0) {
        return;
    }
    Ov004_PlaySound(UI_SOUND_DECIDE);
    Ov004_SetScreen(Ov004_CloseTestFailed);
}
