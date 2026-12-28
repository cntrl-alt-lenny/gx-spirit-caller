#include "../game/library_objects.h"

/* The channel count at 0x120 lies in SndArcStrmPlayer.unk11c. */
typedef struct {
    SndStrm strm;
    char pad70[0x120 - sizeof(SndStrm)];
    int channelRefs;
} PlayerChannels;

extern void NNS_SndStrmFreeChannel(SndStrm *stream);

void FreeChannel(SndArcStrmPlayer *player) {
    PlayerChannels *channels = (PlayerChannels *)player;
    int refs = channels->channelRefs;
    if (refs == 0) {
        return;
    }
    channels->channelRefs = refs - 1;
    if (channels->channelRefs != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&channels->strm);
}
