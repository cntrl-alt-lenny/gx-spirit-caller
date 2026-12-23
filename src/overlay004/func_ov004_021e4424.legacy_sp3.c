#include "ov004_setup_keyboard.h"

extern void func_ov004_021e43a8(UiTask *task, void *arg);

/* Slides the keyboard's buttons out; the rows of characters follow. */
void func_ov004_021e4424(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(func_ov004_021fe478(data_ov004_02293b1c->buttons[0], 0), (u32 *)&x,
                      (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    func_ov004_021e4b78(data_ov004_02293b1c->layout, KEYBOARD_BUTTON_ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_02200acc(task, func_ov004_021e43a8);
    }
}
