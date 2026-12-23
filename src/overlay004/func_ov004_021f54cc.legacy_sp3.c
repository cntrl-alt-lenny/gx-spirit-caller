#include "ov004_setup_ui.h"

#define MENU_ENTRIES 4

extern s8 data_ov004_02293bfc;                                  /* entry the cursor is on */
extern const UiRect data_ov004_022097e8[2][MENU_ENTRIES];       /* where each entry is touched */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn data_ov004_02209828[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982a[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982c[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982e[2][MENU_ENTRIES];

/* Whether bit `flag` of the program's mode is set. */
extern BOOL func_ov004_021e7898(int flag);
/* Ends the button bar: 0 back, 1 forward. */
extern void func_ov004_021e3690(int result);
/* Places the frame's four corners. */
extern void func_ov004_021e3bf8(int left, int right, int top, int bottom);
/* Moves the cursor: 0 left, 1 up, 2 right, 3 down. */
extern void func_ov004_021f5178(int direction);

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
