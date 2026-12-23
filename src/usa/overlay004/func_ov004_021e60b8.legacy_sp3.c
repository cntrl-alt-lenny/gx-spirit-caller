#include "ov004_wifi.h"

extern signed char data_ov004_02209150[][4];

void func_ov004_021e60b8(int key)
{
    int old = data_ov004_022938c0->cursor;

    data_ov004_022938c0->cursor = data_ov004_02209150[old][key];
    if (data_ov004_022938c0->cursor == 0xd && (key == 1 || key == 3)) {
        data_ov004_022938c0->previous = old;
    } else if (data_ov004_022938c0->cursor == -1) {
        if (data_ov004_022938c0->previous == 1 || data_ov004_022938c0->previous == 0xa) {
            data_ov004_022938c0->cursor = 0xa;
        } else {
            data_ov004_022938c0->cursor = 0xb;
        }
    } else if (data_ov004_022938c0->cursor == -2) {
        if (data_ov004_022938c0->previous == 1 || data_ov004_022938c0->previous == 0xa) {
            data_ov004_022938c0->cursor = 1;
        } else {
            data_ov004_022938c0->cursor = 2;
        }
    }
    func_ov004_021e618c();
    func_ov004_021f8988(8);
}
