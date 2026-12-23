#include "ov004_wifi.h"

void func_ov004_021e4aec(int mode) {
    int i;
    int first;
    int second;

    first = 0;
    second = 0;

    data_ov004_02293b1c->layout = mode;
    for (i = 0; i < 4; i++) {
        func_ov004_021e4b78(mode, i, data_ov004_0220906c[i * 12].y);
    }
    if (mode == 2) {
        first = 1;
    } else if (mode == 1) {
        second = 1;
    }
    func_ov004_021e4a10(0x2f, first);
    func_ov004_021e4a10(0x30, second);
}
