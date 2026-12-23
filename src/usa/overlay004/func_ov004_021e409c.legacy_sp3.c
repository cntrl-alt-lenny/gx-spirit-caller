#include "ov004_wifi.h"

#define ROW 1

/* Slides the second row of characters out; the first follows. */
void func_ov004_021e409c(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938bc->keys[ROW * KEYBOARD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    func_ov004_021e4964(data_ov004_022938bc->layout, ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_0220086c(task, func_ov004_021e4020);
    }
}
