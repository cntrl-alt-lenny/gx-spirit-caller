#include "ov004_wifi.h"

#define ROW 2

/* Slides the third row of digits out; the second follows. */
void Ov004_SlideOutDigitRow3(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_NumberPad->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    Ov004_PlaceNumberPadRow(ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        Ov004_SetTaskFunc(task, Ov004_SlideOutDigitRow2);
    }
}
