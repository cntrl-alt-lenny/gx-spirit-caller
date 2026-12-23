#include "ov004_wifi.h"

extern u8 data_ov004_02293acc;
extern char data_ov004_0220a40c[];
extern UiRect data_ov004_02208fa0;

BOOL func_ov004_021e3834(int id, int pos, int value)
{
    UiCanvas *win;
    u16 *text;

    if (data_ov004_02293acc != 0) {
        return 0;
    }
    func_ov004_021e3b10(data_ov004_0220a40c, GXS_LoadBG0Scr);
    *(volatile int *)0x04001010 = 0x01920000;
    win = func_ov004_021ff18c(1, 0);
    text = func_ov004_021e7ec8(data_ov004_02293b5c, id, pos, value);
    func_ov004_021fee8c(win, data_ov004_02208fa0.left, data_ov004_02208fa0.top, data_ov004_02208fa0.right,
                        data_ov004_02208fa0.bottom, 2, func_ov004_021e3924(), text);
    func_ov004_021fedac(win);
    data_ov004_02293acc = 1;
    return 1;
}
