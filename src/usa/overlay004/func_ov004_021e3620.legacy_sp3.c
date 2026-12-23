#include "ov004_wifi.h"

extern u8 data_ov004_0229386c;
extern char data_ov004_0220a1ac[];
extern UiRect data_ov004_02208d40;

BOOL func_ov004_021e3620(int id, int pos, int value)
{
    UiCanvas *win;
    u16 *text;

    if (data_ov004_0229386c != 0) {
        return 0;
    }
    func_ov004_021e38fc(data_ov004_0220a1ac, GXS_LoadBG0Scr);
    *(volatile int *)0x04001010 = 0x01920000;
    win = func_ov004_021fef2c(1, 0);
    text = func_ov004_021e7cb4(data_ov004_022938fc, id, pos, value);
    func_ov004_021fec2c(win, data_ov004_02208d40.left, data_ov004_02208d40.top, data_ov004_02208d40.right,
                        data_ov004_02208d40.bottom, 2, func_ov004_021e3710(), text);
    func_ov004_021feb4c(win);
    data_ov004_0229386c = 1;
    return 1;
}
