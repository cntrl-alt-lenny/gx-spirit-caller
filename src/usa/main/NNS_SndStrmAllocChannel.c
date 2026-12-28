#include "../game/library_objects.h"

extern int NNS_SndLockChannel(int mask);

int NNS_SndStrmAllocChannel(SndStrm *stream, int count, unsigned char *channels) {
    int i;
    int mask = 0;

    for (i = 0; i < count; i++) {
        stream->channelNo[i] = channels[i];
        mask |= 1 << channels[i];
    }
    if (NNS_SndLockChannel(mask) == 0) {
        return 0;
    }
    stream->channelCount = count;
    stream->channelMask = mask;
    return 1;
}
