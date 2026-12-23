#include "game/ov004_core.h"

extern int func_0201cd1c(int a0, unsigned short *a1, int a2);
extern int func_02037208(int a0, int a1, int a2, int a3);
void func_ov004_021d1308(void) {
    unsigned short buf[2];
    int *selected = &data_ov004_0220b500.selectedCard[1];
    buf[0] = 14;
    *selected = data_ov004_0220b500.cursor;
    buf[1] = *selected;
    func_0201cd1c(6, buf, 4);
    data_ov004_0220b500.unk3c6c[0] = 1;
    func_02037208(58, -1, 0, 1);
}
