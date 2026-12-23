#include "ov004_wifi.h"

/* Slides the keyboard's buttons out; the rows of characters follow. */
void func_ov004_021e4210(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(func_ov004_021fe218(data_ov004_022938bc->buttons[0], 0), (u32 *)&x,
                      (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    func_ov004_021e4964(data_ov004_022938bc->layout, KEYBOARD_BUTTON_ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_0220086c(task, func_ov004_021e4194);
    }
}
