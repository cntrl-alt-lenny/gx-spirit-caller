#include "ov004_wifi.h"

extern unsigned char data_ov004_02208d90[][2];

void func_ov004_021e3ad0(int type, int x0, int x1, int y)
{
    int i;

    func_ov004_021e39a4();
    for (i = 0; i < 2; i++) {
        data_ov004_022938b0[i] = func_ov004_021fe548(0, data_ov004_02208d90[type][i], 1);
        func_ov004_021fdf50(data_ov004_022938b0[i], -1, 1);
    }
    func_ov004_021fdfc4(data_ov004_022938b0[0], -1, x0, y);
    func_ov004_021fdfc4(data_ov004_022938b0[1], -1, x1, y);
}
