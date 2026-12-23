#include "ov004_wifi.h"

extern char *data_ov004_0220aed0[];
extern void *data_ov004_022939d8;

void func_ov004_021f8ac0(int idx) {
    data_ov004_022939d8 = func_ov004_021fdb14(func_ov004_021e3944(data_ov004_0220aed0[idx]), 0, 4);
    func_ov004_02200900(1, func_ov004_021f8a74, 0, 0x78);
}
