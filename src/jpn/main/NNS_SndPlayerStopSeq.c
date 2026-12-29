#include "../game/sequence_player.h"
#include "../game/library_objects.h"

struct SndSeqPlayer;

void NNS_SndPlayerStopSeq(SndHandle *handle, int frames) {
    NNSi_SndPlayerStopSeq(handle->player, frames);
}
