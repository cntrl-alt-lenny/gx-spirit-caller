#include "ov004_wifi.h"

void Ov004_SlideOutDigitRow4(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_NumberPad->digits[9], (u32 *)&x, (u32 *)&y);
    y += 0xc;
    Ov004_PlaceNumberPadRow(3, y);
    if (y >= 0xc0) {
        Ov004_SetTaskFunc(task, Ov004_SlideOutDigitRow3);
    }
}
