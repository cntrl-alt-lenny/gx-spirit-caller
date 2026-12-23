#include "game/ov004_core.h"

extern void func_0201cd1c(int a, void *b, int c);
extern void func_02037208(int a, int b, int c, int d);

void func_ov004_021d12b0(void) {
    short buf;
    data_ov004_0220b500.unk9c = 1;
    data_ov004_0220b500.nextScreen = 7;
    buf = 11;
    func_0201cd1c(6, &buf, 2);
    data_ov004_0220b500.unk3c6c[1] = 0;
    func_02037208(58, -1, 0, 1);
}
