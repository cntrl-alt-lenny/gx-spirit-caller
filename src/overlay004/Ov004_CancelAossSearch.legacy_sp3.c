#include "ov004_wifi.h"

extern u8 gOv004_AossFound;

void Ov004_CancelAossSearch(void) {
    Ov004_StopSound();
    Ov004_PlaySound(UI_SOUND_BACK);
    gOv004_AossFound = 0;
    Ov004_SetScreen(Ov004_CloseAossSearch);
}
