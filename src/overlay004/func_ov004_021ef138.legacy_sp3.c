#include "ov004_wifi.h"

typedef void (*LoadFunc)(void);

extern char data_ov004_0220acbc[];

void func_ov004_021ef138(void) {
    int status;

    func_ov004_021e37f0();
    func_ov004_02200310(data_ov004_02293bbc->cursor);
    func_ov004_021feff8(0);
    func_ov004_021e3b10(data_ov004_0220acbc, GX_LoadOBJPltt);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e78e0(&status, 0);
    if (status >= 3) {
        status++;
    }
    func_ov004_021e7944(2, 1);
    func_ov004_021e7908(0, status + 3);
    func_ov004_021e7958(func_ov004_021f26e8);
    func_ov004_021ff92c(&data_ov004_02293bbc);
}
