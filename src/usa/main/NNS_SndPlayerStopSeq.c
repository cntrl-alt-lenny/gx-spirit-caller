#include "../game/library_objects.h"

struct SndSeqPlayer;
extern void NNSi_SndPlayerStopSeq(struct SndSeqPlayer *player, int frames);

void NNS_SndPlayerStopSeq(SndHandle *handle, int frames) {
    NNSi_SndPlayerStopSeq(handle->player, frames);
}
