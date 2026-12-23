#include "ov004_wifi.h"

#define MENU_ENTRIES 4

extern s8 data_ov004_0229399c;                                  /* entry the cursor is on */
extern const UiRect data_ov004_02209588[2][MENU_ENTRIES];       /* where each entry is touched */
/* The members by their own symbols: check_references.py refuses base + offset. */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn data_ov004_022095c8[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095ca[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095cc[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095ce[2][MENU_ENTRIES];

/* Handles stylus and buttons on the main menu. */
void func_ov004_021f526c(void) {
    u32 i;

    for (i = 0; i < MENU_ENTRIES; i++) {
        if (func_ov004_021ff9f0(&data_ov004_02209588[func_ov004_021e7684(1)][i])) {
            func_ov004_021e347c(1);
            data_ov004_0229399c = i;
            func_ov004_021e39e4(data_ov004_022095c8[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                                data_ov004_022095cc[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                                data_ov004_022095ca[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                                data_ov004_022095ce[func_ov004_021e7684(1)][data_ov004_0229399c][0]);
            return;
        }
    }
    if (func_ov004_021ffb10(UI_KEY_A)) {
        func_ov004_021e347c(1);
        return;
    }
    if (func_ov004_021ffb10(UI_KEY_B)) {
        func_ov004_021e347c(0);
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_UP)) {
        func_ov004_021f4f18(1);
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_DOWN)) {
        func_ov004_021f4f18(3);
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_LEFT)) {
        func_ov004_021f4f18(0);
        return;
    }
    if (func_ov004_021ffaec(UI_KEY_RIGHT)) {
        func_ov004_021f4f18(2);
    }
}
