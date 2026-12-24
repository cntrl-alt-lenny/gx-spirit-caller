#include "ov004_wifi.h"

void Ov004_SlideInKeyboardButtons(struct UiTask *task, void *arg) {
    int x;
    int y;

    Ov004_GetSpritePosition(gOv004_Keyboard->buttons[0], 0, &x, &y);
    y -= 0xc;
    if (y > gOv004_KeyboardButtonCorners[0].y) {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 4, y);
    } else {
        Ov004_PlaceKeyboardRow(gOv004_Keyboard->layout, 4, gOv004_KeyboardButtonCorners[0].y);
        Ov004_ShowKeyboardCursor();
        Ov004_SetTaskFunc(task, Ov004_UpdateKeyboard);
    }
}
