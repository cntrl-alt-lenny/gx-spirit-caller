#include "../game/wireless_library.h"
#include "../game/pxi_callbacks.h"
#include <nitro/os_irq.h>
#include <nitro/wm.h>

extern void WmClearFifoRecvFlag(void);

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
