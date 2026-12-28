#include <nitro/os_irq.h>
#include <nitro/wm.h>

extern void WmClearFifoRecvFlag(void);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern int gWmSystemWork;
extern unsigned short gWmInitialized;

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
    gWmSystemWork = 0;
    gWmInitialized = 0;
    OS_RestoreIrq(saved);
    return 0;
}
