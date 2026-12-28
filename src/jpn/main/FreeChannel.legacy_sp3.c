#include "../game/library_objects.h"

/* The channel count at 0x120 lies in SndArcStrmPlayer.unk11c. */
typedef struct {
    SndStrm strm;
    char pad70[0x120 - 0x70];
    int channelRefs;
} PlayerChannels;

extern void NNS_SndStrmFreeChannel(SndStrm *stream);

void FreeChannel(SndArcStrmPlayer *player) {
    PlayerChannels *o = (PlayerChannels *)player;
    int c = o->channelRefs;
    if (c == 0) {
        return;
    }
    o->channelRefs = c - 1;
    if (o->channelRefs != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&o->strm);
}
