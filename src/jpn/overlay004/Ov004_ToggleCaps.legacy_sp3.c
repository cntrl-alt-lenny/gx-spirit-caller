#include "ov004_wifi.h"

void Ov004_ToggleCaps(void) {
    Ov004_SetKeyboardLayout(gOv004_Keyboard->layout == 2 ? 0 : 2);
    Ov004_PlaySound(UI_SOUND_TYPE);
}
