/* BeginSleep_nns_snd_main: straight call sequence; save one retval, reuse it last. */
#include <nitro/snd.h>

extern void NNSi_SndCaptureBeginSleep(void);
extern void SND_StopTimer(int a, int b, int c, int d);

void BeginSleep_nns_snd_main(void) {
    int saved;
    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    saved = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(saved);
}
