#include "ov004_wifi.h"

extern const UiRect data_ov004_02209248;
extern u8 data_ov004_02293930;
extern u8 data_ov004_02293934;

void func_ov004_021eb82c(void)
{
    u16 name[11];
    ConsoleInfo *info = func_ov004_021e80a4();
    UiCanvas *text = func_ov004_021fef2c(0, 0);

    data_ov004_02293934 = 0;
    data_ov004_02293930 = 0;
    func_ov004_021eb790();
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(info->name, name, info->nameLength << 1);
    func_ov004_021fec2c(text, data_ov004_02209248.left, data_ov004_02209248.top,
                        data_ov004_02209248.right - data_ov004_02209248.left,
                        data_ov004_02209248.bottom - data_ov004_02209248.top, 2, 0x480, name);
    func_ov004_021feb4c(text);
    func_ov004_021e80cc(func_ov004_021eb47c);
    func_ov004_021e7744(func_ov004_021eb754);
}
