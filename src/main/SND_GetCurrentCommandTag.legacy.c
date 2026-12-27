#include <nitro/os_irq.h>

extern void *data_021a6754;
extern int   data_021a6750;
extern int   data_021a676c;

int SND_GetCurrentCommandTag(void) {
    int saved = OS_DisableIrq();
    int v = data_021a6754 == 0 ? data_021a6750 : data_021a676c;
    OS_RestoreIrq(saved);
    return v;
}
