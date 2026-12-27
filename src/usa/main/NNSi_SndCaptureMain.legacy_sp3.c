#include <nnsys/snd.h>

extern char data_021a516c[];
extern void NNSi_SndFaderUpdate(void *p);
extern int NNSi_SndFaderIsFinished(void *p);
extern void SND_SetChannelVolume(void *channels, int volume, int c);

void NNSi_SndCaptureMain(void) {
    char *d = data_021a516c;
    char *p;
    int v;

    if (*(int *)d == 0) {
        return;
    }
    if (*(int *)(d + 4) != 0) {
        return;
    }
    p = d + 0x3c;
    NNSi_SndFaderUpdate(p);
    if (*(int *)(d + 0x4c) != 0) {
        if (NNSi_SndFaderIsFinished(p) != 0) {
            NNSi_SndCaptureStop();
            return;
        }
    }
    v = NNSi_SndFaderGet(p) >> 8;
    if (v == *(int *)(d + 0x50)) {
        return;
    }
    SND_SetChannelVolume(*(void **)(d + 0x24), v, 0);
    *(int *)(d + 0x50) = v;
}
