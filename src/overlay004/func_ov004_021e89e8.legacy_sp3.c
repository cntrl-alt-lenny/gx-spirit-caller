#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209408[];
extern const UiRectColumn data_ov004_0220940a[];
extern const UiRectColumn data_ov004_0220940c[];
extern const UiRectColumn data_ov004_0220940e[];
extern u8 data_ov004_02293b60;

void func_ov004_021e89e8(int mode) {
    if (mode == 1) {
        return;
    }
    if (mode == 3) {
        return;
    }
    data_ov004_02293b60 ^= 1;
    func_ov004_021f8be8(8);
    func_ov004_021e3bf8(data_ov004_02209408[data_ov004_02293b60][0],
                        data_ov004_0220940c[data_ov004_02293b60][0],
                        data_ov004_0220940a[data_ov004_02293b60][0],
                        data_ov004_0220940e[data_ov004_02293b60][0]);
}
