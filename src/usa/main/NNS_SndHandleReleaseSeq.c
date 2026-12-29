#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndHandleReleaseSeq(SndHandle *handle) {
    SndSeqPlayer *player = handle->player;
    if (player != 0) {
        player->handle = 0;
        handle->player = 0;
    }
}
