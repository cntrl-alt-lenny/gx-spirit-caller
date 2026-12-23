#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209408[];
extern const UiRectColumn data_ov004_0220940a[];
extern const UiRectColumn data_ov004_0220940c[];
extern const UiRectColumn data_ov004_0220940e[];
extern u8 data_ov004_02293b60;

void func_ov004_021e8f50(void) {
    func_ov004_021e8e5c();
    func_ov004_021e3e68(0);
    func_ov004_021e3834(0x2e, -1, 0);
    func_ov004_021f8d20(4);
    func_ov004_021e3bf8(data_ov004_02209408[data_ov004_02293b60][0],
                        data_ov004_0220940c[data_ov004_02293b60][0],
                        data_ov004_0220940a[data_ov004_02293b60][0],
                        data_ov004_0220940e[data_ov004_02293b60][0]);
    func_ov004_021e7958(func_ov004_021e8e00);
}
