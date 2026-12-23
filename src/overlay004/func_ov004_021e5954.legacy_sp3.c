#include "ov004_wifi.h"

#define ROW 2
#define ROW_KEY (ROW * KEYBOARD_COLUMNS)

/* Slides the third row of characters in; the last follows. */
void func_ov004_021e5954(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_02293b1c->keys[ROW_KEY], (u32 *)&x, (u32 *)&y);
    y -= KEYBOARD_SLIDE_STEP;
    if (y > data_ov004_0220906c[ROW_KEY].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, ROW, y);
        return;
    }
    func_ov004_021e4b78(data_ov004_02293b1c->layout, ROW, data_ov004_0220906c[ROW_KEY].y);
    func_ov004_021e4b78(data_ov004_02293b1c->layout, ROW + 1, UI_SCREEN_HEIGHT);
    func_ov004_02200acc(task, func_ov004_021e58a4);
}
