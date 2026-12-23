#include "ov004_wifi.h"

extern const char *data_ov004_0220a390[];

void func_ov004_021e3c54(int index) {
    void *file;

    file = func_ov004_021fdb14(func_ov004_021e3944(data_ov004_0220a390[index]), 0, 4);
    MIi_CpuCopyFast(file, data_ov004_022938b4, 0xc0);
    func_ov004_021fdad8(file);
    func_ov004_02200900(1, func_ov004_021e3bd4, 0, 0x78);
}
