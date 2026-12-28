/* WM_SetIndCallback: sets who gets WM_EVENT_INDICATION. */
#include "../game/wireless_library.h"
#include <nitro/os_irq.h>
#include <nitro/wm.h>

int WM_SetIndCallback(void *callback) {
    int irq = OS_DisableIrq();
    int result = WMi_CheckInitialized();
    WmWork *work;

    if (result != 0) {
        OS_RestoreIrq(irq);
        return result;
    }
    work = WMi_GetSystemWork();
    work->indicationCallback = (WmCallback)callback;
    OS_RestoreIrq(irq);
    return WM_ERRCODE_SUCCESS;
}
