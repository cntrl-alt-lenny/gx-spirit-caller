#include "ov004_wifi.h"

void func_ov004_021e48d8(int mode) {
    int i;
    int first;
    int second;

    first = 0;
    second = 0;

    data_ov004_022938bc->layout = mode;
    for (i = 0; i < 4; i++) {
        func_ov004_021e4964(mode, i, data_ov004_02208e0c[i * 12].y);
    }
    if (mode == 2) {
        first = 1;
    } else if (mode == 1) {
        second = 1;
    }
    func_ov004_021e47fc(0x2f, first);
    func_ov004_021e47fc(0x30, second);
}
