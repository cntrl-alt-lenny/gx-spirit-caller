#include "ov004_wifi.h"

extern char data_ov004_0220a9ec[];

void func_ov004_021ee2c4(void)
{
    int a;
    int b;

    func_ov004_021e35dc();
    func_ov004_022000b0(data_ov004_02293958->cursor);
    func_ov004_021fed98(0);
    func_ov004_021e38fc(data_ov004_0220a9ec, GX_LoadOBJPltt);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x15);
    func_ov004_021e76cc(&a, &b);
    if (b == 0) {
        func_ov004_021e7730(2, 1);
        func_ov004_021e76f4(0, a);
        func_ov004_021e7744(func_ov004_021f2488);
    } else if (data_ov004_02293958->outcome == 0) {
        func_ov004_021e7730(0, 1);
        func_ov004_021e76f4(1, 0);
        func_ov004_021e7744(func_ov004_021edd14);
    } else {
        func_ov004_021e7730(0, 0);
        func_ov004_021e76f4(0, 1);
        func_ov004_021e7744(func_ov004_021f60b8);
    }
    func_ov004_021ff6cc(&data_ov004_02293958);
}
