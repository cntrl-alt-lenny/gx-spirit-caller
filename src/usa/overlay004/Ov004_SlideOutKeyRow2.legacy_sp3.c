#include "ov004_wifi.h"

#define ROW 1

/* Slides the second row of characters out; the first follows. */
void Ov004_SlideOutKeyRow2(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_Keyboard->keys[ROW * KEYBOARD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        Ov004_SetTaskFunc(task, Ov004_SlideOutKeyRow1);
    }
}
