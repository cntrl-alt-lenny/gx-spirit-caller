#include "ov004_wifi.h"

extern const char *data_ov004_0220a5f0[];

void func_ov004_021e3e68(int index) {
    void *file;

    file = func_ov004_021fdd74(func_ov004_021e3b58(data_ov004_0220a5f0[index]), 0, 4);
    MIi_CpuCopyFast(file, data_ov004_02293b14, 0xc0);
    func_ov004_021fdd38(file);
    func_ov004_02200b60(1, func_ov004_021e3de8, 0, 0x78);
}
