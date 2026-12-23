#include "ov004_wifi.h"

#define LAST_ROW (KEYBOARD_ROWS - 1)
#define LAST_ROW_KEY (LAST_ROW * KEYBOARD_COLUMNS)

/* Slides the last row of characters in; the buttons follow. */
void func_ov004_021e5690(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_022938bc->keys[LAST_ROW_KEY], (u32 *)&x, (u32 *)&y);
    y -= KEYBOARD_SLIDE_STEP;
    if (y > data_ov004_02208e0c[LAST_ROW_KEY].y) {
        func_ov004_021e4964(data_ov004_022938bc->layout, LAST_ROW, y);
        return;
    }
    func_ov004_021e4964(data_ov004_022938bc->layout, LAST_ROW, data_ov004_02208e0c[LAST_ROW_KEY].y);
    func_ov004_021e4964(data_ov004_022938bc->layout, KEYBOARD_BUTTON_ROW, UI_SCREEN_HEIGHT);
    func_ov004_0220086c(task, func_ov004_021e55f4);
}
