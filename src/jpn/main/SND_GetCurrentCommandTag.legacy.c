#include <nitro/os_irq.h>

extern void *data_021a6674;
extern int   data_021a6670;
extern int   data_021a668c;

int SND_GetCurrentCommandTag(void) {
    int saved = OS_DisableIrq();
    int v = data_021a6674 == 0 ? data_021a6670 : data_021a668c;
    OS_RestoreIrq(saved);
    return v;
}
