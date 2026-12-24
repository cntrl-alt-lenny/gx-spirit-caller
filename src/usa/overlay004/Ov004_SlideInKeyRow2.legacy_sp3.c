#include "ov004_wifi.h"

/* Slides the second row of characters in; the third follows. */
void Ov004_SlideInKeyRow2(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_Keyboard->keys[12], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > gOv004_KeyCorners[12].y) {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 1, y);
        return;
    }
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 1, gOv004_KeyCorners[12].y);
    Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 2, 0xc0);
    Ov004_SetTaskFunc(task, Ov004_SlideInKeyRow3);
}
