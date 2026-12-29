#include "../game/sound_capture.h"
#include "../game/library_objects.h"

void FreeChannel(SndArcStrmPlayer *player) {
    int refs = player->channelRefs;
    if (refs == 0) {
        return;
    }
    player->channelRefs = refs - 1;
    if (player->channelRefs != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(&player->strm);
}
