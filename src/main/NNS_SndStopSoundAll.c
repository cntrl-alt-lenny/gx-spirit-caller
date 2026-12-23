/* NNS_SndStopSoundAll: clean boot/init call sequence with constant args.
 * The 0xffff literal is pool-loaded once and reused for the first three
 * args of SND_StopTimer (r0=r1=r2=0xffff, r3=0). SND_GetCurrentCommandTag's return
 * is cached in a callee-saved reg, SND_FlushCommand(1) is called, then the
 * cached value is passed to SND_WaitForCommandProc.
 */

#include <nitro/snd.h>
#include <nnsys/snd.h>

extern void NNS_SndPlayerStopSeqAll(int a);
extern void func_0208aa0c(int a);
extern void SNDi_SetSurroundDecay(int a);
extern void SND_StopTimer(int a, int b, int c, int d);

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
