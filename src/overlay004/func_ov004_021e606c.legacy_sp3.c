#include "ov004_wifi.h"

#define ROW 0

/* Slides the first row of digits out, the last one to go. */
void func_ov004_021e606c(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_02293b20->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    func_ov004_021e6508(ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_02200acc(task, func_ov004_021e5fa8);
    }
}
