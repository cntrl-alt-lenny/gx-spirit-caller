#include "../game/ov004_core.h"

extern int func_0201ccc8(int a0, unsigned short *a1, int a2);
extern int func_020371b8(int a0, int a1, int a2, int a3);
void func_ov004_021d1228(void) {
    unsigned short buf[2];
    int *selected = &data_ov004_0220b2a0.selectedCard[1];
    buf[0] = 14;
    *selected = data_ov004_0220b2a0.cursor;
    buf[1] = *selected;
    func_0201ccc8(6, buf, 4);
    data_ov004_0220b2a0.unk3c6c[0] = 1;
    func_020371b8(58, -1, 0, 1);
}
