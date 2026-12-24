/* WM_Finish: critsec — disable, query, conditional 3-helper chain, restore. */

#include <nitro/os_irq.h>
#include <nitro/wm.h>

extern void WmClearFifoRecvFlag(void);
extern void PXI_SetFifoRecvCallback(int a, int b);

extern int data_021a8c4c;
extern unsigned short data_021a8c48;

int WM_Finish(void) {
    int saved = OS_DisableIrq();
    if (WMi_CheckInitialized() != 0) {
        OS_RestoreIrq(saved);
        return 3;
    }
    {
        int r = WMi_CheckStateEx(1, 0);
        if (r != 0) return r;
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(0xa, 0);
    data_021a8c4c = 0;
    data_021a8c48 = 0;
    OS_RestoreIrq(saved);
    return 0;
}
