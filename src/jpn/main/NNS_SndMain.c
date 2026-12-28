#include <nitro/snd.h>

extern SndCommand *SND_RecvCommandReply(int a);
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
