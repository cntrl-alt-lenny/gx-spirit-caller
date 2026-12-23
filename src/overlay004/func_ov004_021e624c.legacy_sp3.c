#include "ov004_wifi.h"

/* Slides the number pad's buttons out; the rows of digits follow. */
void func_ov004_021e624c(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(func_ov004_021fe478(data_ov004_02293b20->wideKeys[0], 0), (u32 *)&x,
                      (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    func_ov004_021e6508(NUMPAD_BUTTON_ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_02200acc(task, func_ov004_021e61d4);
    }
}
