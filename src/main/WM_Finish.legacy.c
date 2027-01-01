#include "game/wireless_library.h"
#include "game/pxi_callbacks.h"
#include <nitro/os_irq.h>
#include <nitro/wm.h>

extern void WmClearFifoRecvFlag(void);

/* The opposite of WM_Init. In a wrong state the original returns with the interrupts still off. */
int WM_Finish(void) {
    int saved = OS_DisableIrq();

    if (WMi_CheckInitialized() != 0) {
        OS_RestoreIrq(saved);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    {
        int result = WMi_CheckStateEx(1, WM_STATE_INITIALIZED);

        if (result != WM_ERRCODE_SUCCESS) {
            return result;
        }
    }
    WmClearFifoRecvFlag();
    PXI_SetFifoRecvCallback(PXI_TAG_WIRELESS, 0);
    gWmSystemWork = 0;
    gWmInitialized = 0;
    OS_RestoreIrq(saved);
    return WM_ERRCODE_SUCCESS;
}
