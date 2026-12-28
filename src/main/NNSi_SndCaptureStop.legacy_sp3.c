#include <nitro/os_sync.h>
#include <nitro/snd.h>

struct S {
    int active;
    int f4;
    char pad8[0x18];
    int f20;
    int f24;
    int f28;
    int f2c;
};
extern struct S gNNSi_SndCaptureState;
extern char gSndCaptureMessageQueue[];
extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int d);
extern void NNS_SndUnlockCapture(unsigned int mask);
extern void NNS_SndUnlockChannel(int a);
extern void NNS_SndFreeAlarm(int bit);
extern void SND_SetOutputSelector(int leftSource, int rightSource, int channel1NotMixed,
    int channel3NotMixed);

void NNSi_SndCaptureStop(void) {
    struct S *s = &gNNSi_SndCaptureState;
    int ok;
    int mask;

    if (s->active == 0) {
        return;
    }
    ok = s->f2c >= 0;
    if (ok) {
        mask = 1 << s->f2c;
    } else {
        mask = 0;
    }
    SND_StopTimer(s->f24, s->f28, mask, 0);
    if (ok) {
        int t = SND_GetCurrentCommandTag();

        SND_FlushCommand(1);
        SND_WaitForCommandProc(t);
        while (OS_ReceiveMessage(gSndCaptureMessageQueue, 0, 0) != 0) {
        }
    }
    if (s->f28 != 0) {
        NNS_SndUnlockCapture(s->f28);
    }
    if (s->f20 != 0) {
        NNS_SndUnlockChannel(s->f20);
    }
    if (ok) {
        NNS_SndFreeAlarm(s->f2c);
    }
    if (s->f4 == 1) {
        SND_SetOutputSelector(0, 0, 0, 0);
    }
    s->active = 0;
}
