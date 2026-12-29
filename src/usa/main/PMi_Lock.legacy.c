#include <nitro/os_irq.h>

#include "../game/power.h"

int PMi_Lock(void) {
    int saved = OS_DisableIrq();
    if (gPmiWork.busy != 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    gPmiWork.busy = 1;
    OS_RestoreIrq(saved);
    return 1;
}
