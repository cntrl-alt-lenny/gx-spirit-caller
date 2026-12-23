#include "ov004_wifi.h"

extern char data_ov004_0220ac4c[];

void func_ov004_021ee524(void)
{
    int a;
    int b;

    func_ov004_021e37f0();
    func_ov004_02200310(data_ov004_02293bb8->cursor);
    func_ov004_021feff8(0);
    func_ov004_021e3b10(data_ov004_0220ac4c, GX_LoadOBJPltt);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e78e0(&a, &b);
    if (b == 0) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7908(0, a);
        func_ov004_021e7958(func_ov004_021f26e8);
    } else if (data_ov004_02293bb8->outcome == 0) {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7908(1, 0);
        func_ov004_021e7958(func_ov004_021edf74);
    } else {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7908(0, 1);
        func_ov004_021e7958(func_ov004_021f6318);
    }
    func_ov004_021ff92c(&data_ov004_02293bb8);
}
