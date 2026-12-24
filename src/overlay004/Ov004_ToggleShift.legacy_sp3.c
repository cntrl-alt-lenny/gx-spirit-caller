#include "ov004_wifi.h"

void Ov004_ToggleShift(void) {
    Ov004_SetKeyboardLayout(gOv004_Keyboard->layout != 1);
    Ov004_PlaySound(UI_SOUND_TYPE);
}
