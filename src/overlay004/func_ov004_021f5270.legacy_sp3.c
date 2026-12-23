#include "ov004_setup_ui.h"

extern s8 data_ov004_02293bfc;      /* entry chosen on the main menu */
extern u8 data_ov004_02293c00;      /* whether one was chosen */
extern void *data_ov004_02293c04;   /* the menu's palette */

/* Whether the display (1 top, 0 bottom) is still fading. */
extern u8 func_ov004_021fed24(int display);
extern BOOL func_ov004_021e3650(void);
extern void func_ov004_021e3bb8(void);
extern BOOL func_ov004_021e37f0(void);
extern void func_ov004_021fdd38(void *memory);
/* Hides layers of a display. */
extern void func_ov004_021ff834(int display, int layers);
extern void func_ov004_021f0190(u8 value);

extern void func_ov004_021f50b0(void);
extern void func_ov004_021f423c(void);
extern void func_ov004_021ec5d4(void);
extern void func_ov004_021f3c94(void);
extern void func_ov004_021f26e8(void);

/* Leaves the main menu for the chosen screen once it has faded out. */
void func_ov004_021f5270(void) {
    if (func_ov004_021fed24(1)) {
        return;
    }
    if (func_ov004_021fed24(0)) {
        return;
    }
    if (!func_ov004_021e3650()) {
        return;
    }
    func_ov004_021e3bb8();
    func_ov004_021e37f0();
    func_ov004_021fdd38(data_ov004_02293c04);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x14);
    if (!data_ov004_02293c00) {
        func_ov004_021e7944(2, 0);
        func_ov004_021e7958(func_ov004_021f50b0);
        return;
    }
    switch (data_ov004_02293bfc) {
    case 0:
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f423c);
        break;
    case 1:
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021ec5d4);
        break;
    case 2:
        func_ov004_021e7944(2, 1);
        func_ov004_021e7958(func_ov004_021f3c94);
        break;
    case 3:
        func_ov004_021e7944(2, 0);
        func_ov004_021e7908(0, 0);
        func_ov004_021f0190(1);
        func_ov004_021e7958(func_ov004_021f26e8);
        break;
    }
}
