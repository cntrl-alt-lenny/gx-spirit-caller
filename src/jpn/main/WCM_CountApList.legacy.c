#include <nitro/os_irq.h>
#include <nitro/wcm.h>

#include "../game/library_objects.h"

int WCM_CountApList(void) {
    int saved = OS_DisableIrq();
    WcmWork *work = WCMi_GetSystemWork();
    int result = 0;
    if (work == 0) {
        OS_RestoreIrq(saved);
        return result;
    }
    {
        WcmApList *list = work->apList;
        if (list != 0 && work->apListSize > sizeof(WcmApList)) {
            result = list->count;
        }
    }
    OS_RestoreIrq(saved);
    return result;
}
