#include "ov004_wifi.h"

extern const UiRect data_ov004_022094a8;
extern u8 data_ov004_02293b90;
extern u8 data_ov004_02293b94;

void func_ov004_021eba40(void)
{
    u16 name[11];
    ConsoleInfo *info = func_ov004_021e82b8();
    UiCanvas *text = func_ov004_021ff18c(0, 0);

    data_ov004_02293b94 = 0;
    data_ov004_02293b90 = 0;
    func_ov004_021eb9a4();
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(info->name, name, info->nameLength << 1);
    func_ov004_021fee8c(text, data_ov004_022094a8.left, data_ov004_022094a8.top,
                        data_ov004_022094a8.right - data_ov004_022094a8.left,
                        data_ov004_022094a8.bottom - data_ov004_022094a8.top, 2, 0x480, name);
    func_ov004_021fedac(text);
    func_ov004_021e82e0(func_ov004_021eb690);
    func_ov004_021e7958(func_ov004_021eb968);
}
