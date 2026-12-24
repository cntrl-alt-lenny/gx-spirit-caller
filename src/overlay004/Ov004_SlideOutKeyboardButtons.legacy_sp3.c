#include "ov004_wifi.h"

/* Slides the keyboard's buttons out; the rows of characters follow. */
void Ov004_SlideOutKeyboardButtons(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(Ov004_GetSpriteEntry(gOv004_Keyboard->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, KEYBOARD_BUTTON_ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        Ov004_SetTaskFunc(task, Ov004_SlideOutKeyRow4);
    }
}
