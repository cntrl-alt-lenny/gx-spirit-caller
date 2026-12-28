#include <nitro/snd.h>

extern void NNSi_SndCaptureBeginSleep(void);
extern void SND_StopTimer(int channels, int capture, unsigned int alarms, int d);

void BeginSleep_nns_snd_main(void *arg) {
    int saved;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    saved = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(saved);
}
