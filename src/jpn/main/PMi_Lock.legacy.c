#include <nitro/os_irq.h>

extern int  data_021a8304;

int PMi_Lock(void) {
    int saved = OS_DisableIrq();
    if (data_021a8304 != 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    data_021a8304 = 1;
    OS_RestoreIrq(saved);
    return 1;
}
