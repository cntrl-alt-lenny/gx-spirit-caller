#include "ov004_wifi.h"

extern s8 data_ov004_0229399c;      /* entry chosen on the main menu */
extern u8 data_ov004_022939a0;      /* whether one was chosen */
extern void *data_ov004_022939a4;   /* the menu's palette */

/* Leaves the main menu for the chosen screen once it has faded out. */
void func_ov004_021f5010(void) {
    if (func_ov004_021feac4(1)) {
        return;
    }
    if (func_ov004_021feac4(0)) {
        return;
    }
    if (!func_ov004_021e343c()) {
        return;
    }
    func_ov004_021e39a4();
    func_ov004_021e35dc();
    func_ov004_021fdad8(data_ov004_022939a4);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x14);
    if (!data_ov004_022939a0) {
        func_ov004_021e7730(2, 0);
        func_ov004_021e7744(func_ov004_021f4e50);
        return;
    }
    switch (data_ov004_0229399c) {
    case 0:
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f3fdc);
        break;
    case 1:
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021ec374);
        break;
    case 2:
        func_ov004_021e7730(2, 1);
        func_ov004_021e7744(func_ov004_021f3a34);
        break;
    case 3:
        func_ov004_021e7730(2, 0);
        func_ov004_021e76f4(0, 0);
        func_ov004_021eff30(1);
        func_ov004_021e7744(func_ov004_021f2488);
        break;
    }
}
