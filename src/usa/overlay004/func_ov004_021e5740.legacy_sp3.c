#include "ov004_wifi.h"

#define ROW 2
#define ROW_KEY (ROW * KEYBOARD_COLUMNS)

/* Slides the third row of characters in; the last follows. */
void func_ov004_021e5740(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938bc->keys[ROW_KEY], (u32 *)&x, (u32 *)&y);
    y -= KEYBOARD_SLIDE_STEP;
    if (y > data_ov004_02208e0c[ROW_KEY].y) {
        func_ov004_021e4964(data_ov004_022938bc->layout, ROW, y);
        return;
    }
    func_ov004_021e4964(data_ov004_022938bc->layout, ROW, data_ov004_02208e0c[ROW_KEY].y);
    func_ov004_021e4964(data_ov004_022938bc->layout, ROW + 1, UI_SCREEN_HEIGHT);
    func_ov004_0220086c(task, func_ov004_021e5690);
}
