#include "ov004_wifi.h"

#define ROW 1

/* Slides the second row of digits out; the first follows. */
void func_ov004_021e5ed0(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938c0->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    func_ov004_021e62f4(ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_0220086c(task, func_ov004_021e5e58);
    }
}
