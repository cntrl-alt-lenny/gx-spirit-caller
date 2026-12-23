#include "ov004_setup_keyboard.h"

#define LAST_ROW (KEYBOARD_ROWS - 1)
#define LAST_ROW_KEY (LAST_ROW * KEYBOARD_COLUMNS)

extern void func_ov004_021e5808(UiTask *task, void *arg);

/* Slides the last row of characters in; the buttons follow. */
void func_ov004_021e58a4(UiTask *task, void *arg) {
    int x;
    int y;

    UiOam_GetPosition(data_ov004_02293b1c->keys[LAST_ROW_KEY], (u32 *)&x, (u32 *)&y);
    y -= KEYBOARD_SLIDE_STEP;
    if (y > data_ov004_0220906c[LAST_ROW_KEY].y) {
        func_ov004_021e4b78(data_ov004_02293b1c->layout, LAST_ROW, y);
        return;
    }
    func_ov004_021e4b78(data_ov004_02293b1c->layout, LAST_ROW, data_ov004_0220906c[LAST_ROW_KEY].y);
    func_ov004_021e4b78(data_ov004_02293b1c->layout, KEYBOARD_BUTTON_ROW, UI_SCREEN_HEIGHT);
    func_ov004_02200acc(task, func_ov004_021e5808);
}
