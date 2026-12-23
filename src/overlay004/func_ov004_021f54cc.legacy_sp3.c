#include "ov004_wifi.h"

#define MENU_ENTRIES 4

extern s8 data_ov004_02293bfc;                                  /* entry the cursor is on */
extern const UiRect data_ov004_022097e8[2][MENU_ENTRIES];       /* where each entry is touched */
/* The members by their own symbols: check_references.py refuses base + offset. */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn data_ov004_02209828[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982a[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982c[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982e[2][MENU_ENTRIES];

/* Handles stylus and buttons on the main menu. */
void func_ov004_021f54cc(void) {
    u32 i;

    for (i = 0; i < MENU_ENTRIES; i++) {
        if (func_ov004_021ffc50(&data_ov004_022097e8[func_ov004_021e7898(1)][i])) {
            func_ov004_021e3690(1);
            data_ov004_02293bfc = i;
            func_ov004_021e3bf8(data_ov004_02209828[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                                data_ov004_0220982c[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                                data_ov004_0220982a[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                                data_ov004_0220982e[func_ov004_021e7898(1)][data_ov004_02293bfc][0]);
            return;
        }
    }
    if (func_ov004_021ffd70(UI_KEY_A)) {
        func_ov004_021e3690(1);
        return;
    }
    if (func_ov004_021ffd70(UI_KEY_B)) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_UP)) {
        func_ov004_021f5178(1);
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_DOWN)) {
        func_ov004_021f5178(3);
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_LEFT)) {
        func_ov004_021f5178(0);
        return;
    }
    if (func_ov004_021ffd4c(UI_KEY_RIGHT)) {
        func_ov004_021f5178(2);
    }
}
