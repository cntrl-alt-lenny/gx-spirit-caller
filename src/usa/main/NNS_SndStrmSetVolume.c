#include "../game/library_objects.h"

typedef unsigned char u8;
struct Pair {
    int v;
    int w;
};
extern struct Pair gNNS_SndStrmChannels[];
extern unsigned short SND_CalcChannelVolume(int a);
extern void SND_SetChannelVolume(int channels, int volume, int hi);

/* volume is in tenths of a decibel. */
void NNS_SndStrmSetVolume(SndStrm *strm, int volume) {
    int i;

    strm->volume = volume;
    for (i = 0; i < strm->channelCount; i++) {
        u8 idx = strm->channelNo[i];
        int v = SND_CalcChannelVolume(strm->volume + gNNS_SndStrmChannels[idx].w);

        SND_SetChannelVolume(1 << idx, v & 0xff, v >> 8);
    }
}
