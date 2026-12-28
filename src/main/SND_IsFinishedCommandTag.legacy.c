#include <nitro/os_irq.h>

extern unsigned int gSndFinishedCommandTag;

int SND_IsFinishedCommandTag(unsigned int arg) {
    int saved = OS_DisableIrq();
    unsigned int v;

    if (arg > gSndFinishedCommandTag) {
        if ((arg - gSndFinishedCommandTag) < 0x80000000u) {
            v = 0;
        } else {
            v = 1;
        }
    } else {
        if ((gSndFinishedCommandTag - arg) < 0x80000000u) {
            v = 1;
        } else {
            v = 0;
        }
    }
    OS_RestoreIrq(saved);
    return v;
}
