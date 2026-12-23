#include "ov004_wifi.h"
#include <nitro/gx.h>

extern int func_0208cc90(void);

void func_ov004_022007b8(void)
{
    GX_SetBankForLCDC(0x1f3);
    MIi_CpuClearFast(0, (void *)0x06800000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x06880000, 0x24000);
    func_0208cc90();
    MIi_CpuClearFast(0x200, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}
