#include <nitro/os_irq.h>

#include "../game/library_objects.h"
extern void StrmCallback(SndStrm *p, int v);
extern void SND_StartTimer(int channels, int capture, int alarms, int a3);

void EndSleep_stream(void *arg) {
    SndStrm *p = arg;

    if ((((int)(p->flags << 30)) >> 31) == 0) {
        return;
    }
    if (p->curBlock != 0) {
        do {
            int irq = OS_DisableIrq();

            StrmCallback(p, 1);
            OS_RestoreIrq(irq);
        } while (p->curBlock != 0);
    }
    SND_StartTimer(p->channelMask, 0, 1 << p->alarmNo, 0);
}
