#include "ov004_wifi.h"

void Ov004_WaitForTextEntryFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_OpenKeyboard();
    Ov004_PlaySound(UI_SOUND_KEYS_OPEN);
    if (gOv004_TextEntry->length == 0) {
        Ov004_EnableDelete(0);
    }
    if (gOv004_TextEntry->length == 0x20) {
        Ov004_EnableTyping(0);
    }
    Ov004_SetScreen(Ov004_WaitForTextEntryKeyboard);
}
