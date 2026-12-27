#include <nitro/os_irq.h>

extern unsigned int data_021a62dc;

unsigned int OS_EnableScheduler(void) {
    int saved = OS_DisableIrq();
    unsigned int v = 0;
    unsigned int c = data_021a62dc;
    if (c != 0) {
        v = c;
        data_021a62dc = c - 1;
    }
    OS_RestoreIrq(saved);
    return v;
}
