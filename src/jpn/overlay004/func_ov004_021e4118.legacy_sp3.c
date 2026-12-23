#include "ov004_wifi.h"

#define ROW 2

/* Slides the third row of characters out; the second follows. */
void func_ov004_021e4118(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938bc->keys[ROW * KEYBOARD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += KEYBOARD_SLIDE_STEP;
    func_ov004_021e4964(data_ov004_022938bc->layout, ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_0220086c(task, func_ov004_021e409c);
    }
}
