#include "ov004_wifi.h"

void Ov004_WaitForAddressEntryFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_OpenNumberPad();
    Ov004_PlaySound(UI_SOUND_KEYS_OPEN);
    if (gOv004_AddressEntry->position == 0) {
        Ov004_EnableNumberPadDelete(0);
        Ov004_EnableNumberPadNext(0);
    } else {
        if (Ov004_IsAddressGroupFullOrAtLeast(0x1a) != 0) {
            Ov004_EnableNumberPadDigits(0);
        }
        Ov004_EnableNumberPadNext(0);
    }
    Ov004_SetScreen(Ov004_WaitForAddressEntryNumberPad);
}
