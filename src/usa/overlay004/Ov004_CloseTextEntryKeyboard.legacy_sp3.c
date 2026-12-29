#include "ov004_wifi.h"

void Ov004_CloseTextEntryKeyboard(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    Ov004_CloseKeyboard();
    Ov004_PlaySound(UI_SOUND_KEYS_CLOSE);
    Ov004_SetScreen(Ov004_HandleTextEntryAnswer);
}
