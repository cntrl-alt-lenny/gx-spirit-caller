#include "ov004_wifi.h"

/* Slides the number pad's buttons out; the rows of digits follow. */
void Ov004_SlideOutNumberPadButtons(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(Ov004_GetSpriteEntry(gOv004_NumberPad->wideKeys[0], 0), (u32 *)&x, (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    Ov004_PlaceNumberPadRow(NUMPAD_BUTTON_ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        Ov004_SetTaskFunc(task, Ov004_SlideOutDigitRow4);
    }
}
