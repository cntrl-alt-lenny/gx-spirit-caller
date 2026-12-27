#include <nitro/os_irq.h>
#include <nitro/wm.h>

extern void WmClearFifoRecvFlag(void);
extern void PXI_SetFifoRecvCallback(int slot, int value);
extern int data_021a8d2c;
extern unsigned short data_021a8d28;

int WM_Finish(void) {
    int saved = OS_DisableIrq();

    if (WMi_CheckInitialized() != 0) {
        OS_RestoreIrq(saved);
        return 3;
    }
    {
        int r = WMi_CheckStateEx(1, 0);

        if (r != 0) {
            return r;
        }
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(0xa, 0);
    data_021a8d2c = 0;
    data_021a8d28 = 0;
    OS_RestoreIrq(saved);
    return 0;
}
