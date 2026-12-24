#include "ov004_wifi.h"

void Ov004_HandleAccessPointSearchAnswer(void) {
    if (Ov004_GetBarResult() != 0) {
        return;
    }
    Ov004_StopSound();
    Ov004_PlaySound(UI_SOUND_BACK);
    Ov004_SetScreen(Ov004_CloseAccessPointSearch);
}
