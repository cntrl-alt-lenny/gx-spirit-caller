#include "ov004_wifi.h"

/* Slides the number pad's buttons out; the rows of digits follow. */
void func_ov004_021e6038(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(func_ov004_021fe218(data_ov004_022938c0->wideKeys[0], 0), (u32 *)&x,
                      (u32 *)&y);
    y += NUMPAD_SLIDE_STEP;
    func_ov004_021e62f4(NUMPAD_BUTTON_ROW, y);
    if (y >= UI_SCREEN_HEIGHT) {
        func_ov004_0220086c(task, func_ov004_021e5fc0);
    }
}
