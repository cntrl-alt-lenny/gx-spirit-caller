#include <nitro/os_irq.h>

extern void *gSndPendingCommandHead;
extern int   gSndFinishedCommandTag;
extern int   gSndCurrentCommandTag;

int SND_GetCurrentCommandTag(void) {
    int saved = OS_DisableIrq();
    int v = gSndPendingCommandHead == 0 ? gSndFinishedCommandTag : gSndCurrentCommandTag;
    OS_RestoreIrq(saved);
    return v;
}
