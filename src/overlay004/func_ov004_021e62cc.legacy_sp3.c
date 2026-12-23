#include "ov004_wifi.h"

extern signed char data_ov004_022093b0[][4];

void func_ov004_021e62cc(int key)
{
    int old = data_ov004_02293b20->cursor;

    data_ov004_02293b20->cursor = data_ov004_022093b0[old][key];
    if (data_ov004_02293b20->cursor == 0xd && (key == 1 || key == 3)) {
        data_ov004_02293b20->previous = old;
    } else if (data_ov004_02293b20->cursor == -1) {
        if (data_ov004_02293b20->previous == 1 || data_ov004_02293b20->previous == 0xa) {
            data_ov004_02293b20->cursor = 0xa;
        } else {
            data_ov004_02293b20->cursor = 0xb;
        }
    } else if (data_ov004_02293b20->cursor == -2) {
        if (data_ov004_02293b20->previous == 1 || data_ov004_02293b20->previous == 0xa) {
            data_ov004_02293b20->cursor = 1;
        } else {
            data_ov004_02293b20->cursor = 2;
        }
    }
    func_ov004_021e63a0();
    func_ov004_021f8be8(8);
}
