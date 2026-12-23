#include "game/ov004_core.h"

extern int func_0201cd1c(int a, void *b, int c);
extern int func_02037208(int a0, int r1, int r2, int r3);
void func_ov004_021cc2a4(void) {
    unsigned short command = 0x13;
    func_0201cd1c(2, &command, 2);
    data_ov004_0220b500.unk74 = 0;
    --data_ov004_0220b500.step;
    func_02037208(0x42, -1, 0, 1);
}
