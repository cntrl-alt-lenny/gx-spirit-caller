#include "ov004_wifi.h"

void Ov004_CloseAddressEntryNumberPad(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    Ov004_CloseNumberPad();
    Ov004_PlaySound(UI_SOUND_KEYS_CLOSE);
    Ov004_SetScreen(Ov004_HandleAddressEntryAnswer);
}
