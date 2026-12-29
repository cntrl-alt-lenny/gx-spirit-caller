#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"

extern SndStreamChannel gNNS_SndStrmChannels[16];

typedef unsigned char u8;

/* volume is in tenths of a decibel. */
void NNS_SndStrmSetVolume(SndStrm *strm, int volume) {
    int i;

    strm->volume = volume;
    for (i = 0; i < strm->channelCount; i++) {
        u8 idx = strm->channelNo[i];
        int v = SND_CalcChannelVolume(strm->volume + gNNS_SndStrmChannels[idx].volumeOffset);

        SND_SetChannelVolume(1 << idx, v & 0xff, v >> 8);
    }
}
