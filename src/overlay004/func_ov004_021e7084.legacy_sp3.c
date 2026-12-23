#include "ov004_setup_numpad.h"

#define ROW 2

/* Slides the third row of digits in; the last follows. */
void func_ov004_021e7084(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_02293b20->digits[ROW * NUMPAD_COLUMNS], (u32 *)&x, (u32 *)&y);
    y -= NUMPAD_SLIDE_STEP;
    if (y > data_ov004_02209350[ROW * NUMPAD_COLUMNS].y) {
        func_ov004_021e6508(ROW, y);
        return;
    }
    func_ov004_021e6508(ROW, data_ov004_02209350[ROW * NUMPAD_COLUMNS].y);
    func_ov004_021e6508(ROW + 1, UI_SCREEN_HEIGHT);
    func_ov004_02200acc(task, func_ov004_021e6fe8);
}
