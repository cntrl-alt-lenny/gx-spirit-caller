#include <nitro/snd.h>
#include <nnsys/snd.h>

extern void NNS_SndPlayerStopSeqAll(int a);
extern void func_0208aa0c(int a);
extern void SNDi_SetSurroundDecay(int decay);
extern void SND_StopTimer(int channels, int capture, int alarms, int d);

void NNS_SndStopSoundAll(void) {
    int x;

    NNS_SndPlayerStopSeqAll(0);
    func_0208aa0c(0);
    NNSi_SndCaptureStop();
    SNDi_SetSurroundDecay(0);
    SND_StopTimer(0xffff, 0xffff, 0xffff, 0);
    x = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(x);
}
