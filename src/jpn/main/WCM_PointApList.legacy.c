#include <nitro/os_irq.h>
#include <nitro/wcm.h>

#include "../game/library_objects.h"

extern WcmApEntry *WcmSearchIndexedApList(int key);

WcmBssDesc *WCM_PointApList(unsigned short arg) {
    int saved = OS_DisableIrq();
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    {
        WcmApEntry *r = WcmSearchIndexedApList(arg);
        if (r == 0) {
            OS_RestoreIrq(saved);
            return 0;
        }
        OS_RestoreIrq(saved);
        return (WcmBssDesc *)r->bssDesc;
    }
}
