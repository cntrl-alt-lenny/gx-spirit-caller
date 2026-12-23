/* WCM_PointApList: critsec — multi-bail with offset-return (sp2p3 .legacy.c). */

#include <nitro/os_irq.h>
#include <nitro/wcm.h>

extern void *WcmSearchIndexedApList(void *arg);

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
