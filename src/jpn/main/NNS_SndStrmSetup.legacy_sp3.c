#include <nitro/os_irq.h>
#include <nnsys/fnd.h>
#include "../game/library_objects.h"

struct Slot {
    int addr;
    int zero;
};
extern struct Slot gNNS_SndStrmChannels[];
extern char gSndStrmList[];
extern void NNS_SndStrmStop(SndStrm *strm);
extern int _u32_div_f(int a, int b);
extern int NNS_SndAllocAlarm(void);
extern void StrmCallback(SndStrm *strm, int status);
extern void AlarmCallback_stream(void *a);
extern void SND_SetupChannelPcm(int channel, int format, int data, int loop, int loopStart,
    int words, int volume, int volumeShift, int timer, int pan);
extern void SND_SetupAlarm(int slot, int delay, int interval, void (*d)(void *), void *e);

int NNS_SndStrmSetup(SndStrm *p, int mode, int buf, int total, int a4, int a5,
    SndStrmCallback callback, void *arg) {
    int tmp;
    int irq;
    int i;

    if ((((int)(p->flags << 31)) >> 31) != 0) {
        NNS_SndStrmStop(p);
    }
    {
        int q = _u32_div_f(total, p->channelCount * (a5 << 5));
        int x;

        q = q * a5;
        p->bufferSize = q << 5;
        x = p->bufferSize;
        if (mode == 1) {
            x = (unsigned int)x >> 1;
        }
        tmp = _u32_div_f(a4 * x, a5);
    }
    p->alarmNo = NNS_SndAllocAlarm();
    if (p->alarmNo < 0) {
        return 0;
    }
    for (i = 0; i < p->channelCount; i++) {
        int ch = p->channelNo[i];

        gNNS_SndStrmChannels[ch].addr = buf + p->bufferSize * i;
        gNNS_SndStrmChannels[ch].zero = 0;
        SND_SetupChannelPcm(ch, mode, gNNS_SndStrmChannels[ch].addr, 1, 0,
            (unsigned int)p->bufferSize >> 2, 0x7f, 0, a4 << 5, 0x40);
    }
    SND_SetupAlarm(p->alarmNo, tmp, tmp, AlarmCallback_stream, p);
    NNS_FndAppendListObject(gSndStrmList, p);
    p->format = mode;
    p->interval = a5;
    p->callback = callback;
    p->callbackArg = arg;
    p->curBlock = 0;
    p->volume = 0;
    p->flags = (p->flags & ~SND_STRM_SET_UP) | SND_STRM_SET_UP;
    irq = OS_DisableIrq();
    /* With one block, the call at set-up fills the whole buffer. */
    p->interval = 1;
    StrmCallback(p, 0);
    p->interval = a5;
    OS_RestoreIrq(irq);
    return 1;
}
