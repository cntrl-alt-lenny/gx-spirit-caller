#include <nitro/os_irq.h>
#include <nitro/wcm.h>

#include "../game/library_objects.h"

int WCM_LockApList(int locked) {
    int saved = OS_DisableIrq();
    WcmWork *work = WCMi_GetSystemWork();
    int prev;

    if (work == 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    if (locked != 0) {
        prev = (work->apListLocked != 0) ? 1 : 0;
        work->apListLocked = 1;
    } else {
        prev = (work->apListLocked != 0) ? 1 : 0;
        work->apListLocked = 0;
    }
    OS_RestoreIrq(saved);
    return prev;
}
