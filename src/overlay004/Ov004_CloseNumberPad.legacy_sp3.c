#include "ov004_wifi.h"

void Ov004_CloseNumberPad(void) {
    Ov004_FreeSprite(gOv004_NumberPad->cursorSprite);
    Ov004_SetTaskFunc(gOv004_NumberPad->task, Ov004_SlideOutNumberPadButtons);
}
