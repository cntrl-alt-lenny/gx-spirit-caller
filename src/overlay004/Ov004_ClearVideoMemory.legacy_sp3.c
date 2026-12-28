#include "ov004_wifi.h"
#include <nitro/gx.h>

#define ALL_BANKS 0x1f3

extern int GX_DisableBankForLCDC(void);     /* takes all banks back from the processor */

void Ov004_ClearVideoMemory(void) {
    GX_SetBankForLCDC(ALL_BANKS);
    MIi_CpuClearFast(0, (void *)0x06800000, 0x40000);
    MIi_CpuClearFast(0, (void *)0x06880000, 0x24000);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(0x200, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0x200, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
}
