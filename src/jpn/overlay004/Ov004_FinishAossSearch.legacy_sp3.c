#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

void Ov004_FinishAossSearch(void) {
    Ov004_ReadAossSearchInput();
    Ov004_UpdateAossSearch();
    Ov004_HandleAossSearchAnswer();
    gOv004_AossFinishFrames++;
    if (gOv004_AossFinishFrames < 0x438) {
        return;
    }
    Ov004_StopSound();
    Ov004_SetScreen(Ov004_CloseAossSearch);
}
