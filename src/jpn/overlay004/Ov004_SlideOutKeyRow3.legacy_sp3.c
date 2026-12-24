#include "ov004_wifi.h"

#define ROW 2

/* Slides the third row of characters out; the second follows. */
void Ov004_SlideOutKeyRow3(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_Keyboard->keys[ROW * KEYBOARD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        Ov004_SetTaskFunc(task, Ov004_SlideOutKeyRow2);
    }
}
