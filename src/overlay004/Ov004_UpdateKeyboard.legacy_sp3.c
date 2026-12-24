#include "ov004_wifi.h"

void Ov004_UpdateKeyboard(UiTask *task, void *arg) {
    Ov004_HandleKeyTouched();
    Ov004_HandleKeyReleased();
    Ov004_HandleKeyHeld();
    Ov004_ReadKeyboardButtons();
}
