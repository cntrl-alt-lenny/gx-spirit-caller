#include "ov004_wifi.h"

#define ROW 2
#define ROW_KEY (ROW * KEYBOARD_COLUMNS)

/* Slides the third row of characters in; the last follows. */
void Ov004_SlideInKeyRow3(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_Keyboard->keys[ROW_KEY], (u32 *)&x, (u32 *)&y);
    y -= KEYBOARD_SLIDE_STEP;
    if (y > gOv004_KeyCorners[ROW_KEY].y) {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, ROW, y);
        return;
    }
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, ROW, gOv004_KeyCorners[ROW_KEY].y);
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, ROW + 1, UI_SCREEN_HEIGHT);
    Ov004_SetTaskFunc(task, Ov004_SlideInKeyRow4);
}
