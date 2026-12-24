#include "ov004_wifi.h"

#define ROW 0

/* Slides the first row of digits in; the second follows. */
void Ov004_SlideInDigitRow1(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_NumberPad->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y -= NUMPAD_SLIDE_STEP;
    if (y > gOv004_NumberPadKeyCorners[ROW * NUMPAD_COLUMNS].y) {
        Ov004_PlaceNumberPadRow(ROW, y);
        return;
    }
    Ov004_PlaceNumberPadRow(ROW, gOv004_NumberPadKeyCorners[ROW * NUMPAD_COLUMNS].y);
    Ov004_PlaceNumberPadRow(ROW + 1, UI_SCREEN_HEIGHT);
    Ov004_SetTaskFunc(task, Ov004_SlideInDigitRow2);
}
