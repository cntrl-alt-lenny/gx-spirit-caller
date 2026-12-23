#include "ov004_wifi.h"

#define ROW 2

/* Slides the third row of digits out; the second follows. */
void func_ov004_021e5f48(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938c0->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    func_ov004_021e62f4(ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_0220086c(task, func_ov004_021e5ed0);
    }
}
