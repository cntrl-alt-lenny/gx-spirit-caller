#include <nitro/os_irq.h>
#include <nitro/wcm.h>

extern void *WcmSearchIndexedApList(void *key);

void *WCM_PointApList(void *arg) {
    int saved = OS_DisableIrq();
    if (WCMi_GetSystemWork() == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    {
        void *r = WcmSearchIndexedApList(arg);
        if (r == 0) {
            OS_RestoreIrq(saved);
            return 0;
        }
        OS_RestoreIrq(saved);
        return (char *)r + 0x10;
    }
}
