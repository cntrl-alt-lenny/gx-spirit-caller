#include "ov004_wifi.h"

void Ov004_SlideInKeyRow1(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(gOv004_Keyboard->keys[0], (u32 *)&x, (u32 *)&y);
    y -= 0xc;
    if (y > gOv004_KeyCorners[0].y) {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 0, y);
    } else {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 0, gOv004_KeyCorners[0].y);
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 1, 0xc0);
        Ov004_SetTaskFunc(task, Ov004_SlideInKeyRow2);
    }
}
