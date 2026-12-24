#include "ov004_wifi.h"

extern const UiPoint gOv004_NumberPadKeyCorners[];

void Ov004_SlideInDigitRow2(struct UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_NumberPad->digits[3], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > gOv004_NumberPadKeyCorners[3].y) {
        Ov004_PlaceNumberPadRow(1, y);
        return;
    }
    Ov004_PlaceNumberPadRow(1, gOv004_NumberPadKeyCorners[3].y);
    Ov004_PlaceNumberPadRow(2, 0xc0);
    Ov004_SetTaskFunc(task, Ov004_SlideInDigitRow3);
}
