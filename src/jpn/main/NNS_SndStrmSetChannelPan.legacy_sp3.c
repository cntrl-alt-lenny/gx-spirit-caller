#include "../game/library_objects.h"

extern void SND_SetChannelPan(int channels, int pan);

void NNS_SndStrmSetChannelPan(SndStrm *stream, int channel, int pan) {
    unsigned char shift;
    if (channel > stream->channelCount - 1) {
        return;
    }
    shift = stream->channelNo[channel];
    SND_SetChannelPan(1 << shift, pan);
}
