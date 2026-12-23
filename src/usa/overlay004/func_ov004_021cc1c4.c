#include "../game/ov004_core.h"

extern int func_0201ccc8(int a, void *b, int c);
extern int func_020371b8(int a0, int r1, int r2, int r3);
void func_ov004_021cc1c4(void) {
    unsigned short command = 0x13;
    func_0201ccc8(2, &command, 2);
    data_ov004_0220b2a0.unk74 = 0;
    --data_ov004_0220b2a0.step;
    func_020371b8(0x42, -1, 0, 1);
}
