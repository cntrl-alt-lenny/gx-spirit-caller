#include "../game/library_objects.h"

extern void NNS_SndUnlockChannel(int x);

void NNS_SndStrmFreeChannel(SndStrm *stream) {
    if (stream->channelMask == 0) {
        return;
    }
    NNS_SndUnlockChannel(stream->channelMask);
    stream->channelMask = 0;
    stream->channelCount = 0;
}
