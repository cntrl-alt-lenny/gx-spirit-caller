#include "ov004_wifi.h"

typedef void (*LoadFunc)(void);

extern char data_ov004_0220aa5c[];

void func_ov004_021eeed8(void) {
    int status;

    func_ov004_021e35dc();
    func_ov004_022000b0(data_ov004_0229395c->cursor);
    func_ov004_021fed98(0);
    func_ov004_021e38fc(data_ov004_0220aa5c, GX_LoadOBJPltt);
    func_ov004_021ff5d4(1, 1);
    func_ov004_021ff5d4(0, 0x15);
    func_ov004_021e76cc(&status, 0);
    if (status >= 3) {
        status++;
    }
    func_ov004_021e7730(2, 1);
    func_ov004_021e76f4(0, status + 3);
    func_ov004_021e7744(func_ov004_021f2488);
    func_ov004_021ff6cc(&data_ov004_0229395c);
}
