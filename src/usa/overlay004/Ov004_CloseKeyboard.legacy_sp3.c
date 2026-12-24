#include "ov004_wifi.h"

void Ov004_CloseKeyboard(void) {
    Ov004_FreeSprite(gOv004_Keyboard->cursor);
    Ov004_SetTaskFunc(gOv004_Keyboard->task, Ov004_SlideOutKeyboardButtons);
}
