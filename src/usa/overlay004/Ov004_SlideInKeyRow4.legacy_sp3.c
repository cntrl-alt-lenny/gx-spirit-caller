#include "ov004_wifi.h"

#define LAST_ROW (KEYBOARD_ROWS - 1)
#define LAST_ROW_KEY (LAST_ROW * KEYBOARD_COLUMNS)

/* Slides the last row of characters in; the buttons follow. */
void Ov004_SlideInKeyRow4(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_Keyboard->keys[LAST_ROW_KEY], (u32 *)&x, (u32 *)&y);
    y -= KEYBOARD_SLIDE_STEP;
    if (y > gOv004_KeyCorners[LAST_ROW_KEY].y) {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, LAST_ROW, y);
        return;
    }
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, LAST_ROW, gOv004_KeyCorners[LAST_ROW_KEY].y);
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, KEYBOARD_BUTTON_ROW, UI_SCREEN_HEIGHT);
    Ov004_SetTaskFunc(task, Ov004_SlideInKeyboardButtons);
}
