#include <nitro/os_irq.h>

extern unsigned int data_021a63bc;

unsigned int OS_DisableScheduler(void) {
    unsigned int prev;          /* leave UNINITIALISED — C-9 trick */
    int saved = OS_DisableIrq();
    unsigned int v = data_021a63bc;
    if (v < 0xffffffffu) {
        prev = v;
        data_021a63bc = v + 1;
    }
    OS_RestoreIrq(saved);
    return prev;
}
