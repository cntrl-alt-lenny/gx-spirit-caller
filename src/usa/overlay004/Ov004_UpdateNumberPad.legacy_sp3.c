#include "ov004_wifi.h"

void Ov004_UpdateNumberPad(UiTask *task, void *arg) {
    Ov004_HandleNumberPadTouched();
    Ov004_HandleNumberPadReleased();
    Ov004_HandleNumberPadHeld();
    Ov004_ReadNumberPadButtons();
}
