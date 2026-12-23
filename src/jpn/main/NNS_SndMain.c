/* NNS_SndMain: poll SND_RecvCommandReply(0) until it returns 0, then run a
 * fixed call sequence. The poll arg is a stable 0 held in a callee-saved
 * reg (mov r4,#0; mov r0,r4 each iteration), so keep it as a local that
 * never changes rather than an immediate.
 */

#include <nitro/snd.h>

extern int  SND_RecvCommandReply(int a);
extern void NNSi_SndPlayerMain(void);
extern void NNSi_SndCaptureMain(void);
extern void NNSi_SndArcStrmMain(void);

void NNS_SndMain(void) {
    int i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
