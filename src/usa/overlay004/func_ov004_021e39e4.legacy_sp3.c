#include "ov004_wifi.h"

void func_ov004_021e39e4(int x0, int x1, int y0, int y1)
{
    int id = 6;
    int i;

    func_ov004_021e39a4();
    for (i = 0; i < 4; i++, id++) {
        data_ov004_022938b0[i] = func_ov004_021fe548(0, id, 1);
        func_ov004_021fdf50(data_ov004_022938b0[i], -1, 1);
    }
    func_ov004_021fdfc4(data_ov004_022938b0[0], -1, x0, y0);
    func_ov004_021fdfc4(data_ov004_022938b0[1], -1, x1, y0);
    func_ov004_021fdfc4(data_ov004_022938b0[2], -1, x0, y1);
    func_ov004_021fdfc4(data_ov004_022938b0[3], -1, x1, y1);
}
