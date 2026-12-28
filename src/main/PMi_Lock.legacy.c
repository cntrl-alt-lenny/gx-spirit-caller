#include <nitro/os_irq.h>

extern int  gPmiWork;

int PMi_Lock(void) {
    int saved = OS_DisableIrq();
    if (gPmiWork != 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    gPmiWork = 1;
    OS_RestoreIrq(saved);
    return 1;
}
