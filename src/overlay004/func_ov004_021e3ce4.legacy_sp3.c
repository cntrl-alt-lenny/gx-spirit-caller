#include "ov004_wifi.h"

extern unsigned char data_ov004_02208ff0[][2];

void func_ov004_021e3ce4(int type, int x0, int x1, int y)
{
    int i;

    func_ov004_021e3bb8();
    for (i = 0; i < 2; i++) {
        data_ov004_02293b10[i] = func_ov004_021fe7a8(0, data_ov004_02208ff0[type][i], 1);
        func_ov004_021fe1b0(data_ov004_02293b10[i], -1, 1);
    }
    func_ov004_021fe224(data_ov004_02293b10[0], -1, x0, y);
    func_ov004_021fe224(data_ov004_02293b10[1], -1, x1, y);
}
