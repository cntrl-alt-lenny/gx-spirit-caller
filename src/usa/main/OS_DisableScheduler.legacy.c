#include <nitro/os_irq.h>

extern unsigned int data_021a62dc;

unsigned int OS_DisableScheduler(void) {
    unsigned int prev;          /* leave UNINITIALISED — C-9 trick */
    int saved = OS_DisableIrq();
    unsigned int v = data_021a62dc;
    if (v < 0xffffffffu) {
        prev = v;
        data_021a62dc = v + 1;
    }
    OS_RestoreIrq(saved);
    return prev;
}
