#include "ov004_wifi.h"

#define ROW 0

/* Slides the first row of digits in; the second follows. */
void func_ov004_021e6fa8(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938c0->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y -= NUMPAD_SLIDE_STEP;
    if (y > data_ov004_022090f0[ROW * NUMPAD_COLUMNS].y) {
        func_ov004_021e62f4(ROW, y);
        return;
    }
    func_ov004_021e62f4(ROW, data_ov004_022090f0[ROW * NUMPAD_COLUMNS].y);
    func_ov004_021e62f4(ROW + 1, UI_SCREEN_HEIGHT);
    func_ov004_0220086c(task, func_ov004_021e6f0c);
}
