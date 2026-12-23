#include "ov004_wifi.h"

extern char *data_ov004_0220b130[];
extern void *data_ov004_02293c38;

void func_ov004_021f8d20(int idx) {
    data_ov004_02293c38 = func_ov004_021fdd74(func_ov004_021e3b58(data_ov004_0220b130[idx]), 0, 4);
    func_ov004_02200b60(1, func_ov004_021f8cd4, 0, 0x78);
}
