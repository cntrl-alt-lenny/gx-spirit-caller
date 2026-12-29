#include "../game/sequence_player.h"
#include "../game/library_objects.h"

/* Notes on the player that it plays sequence seqNo. */
void NNS_SndPlayerSetSeqNo(SndHandle *handle, int seqNo) {
    SndSeqPlayer *player = handle->player;

    if (player) {
        player->seqType = 1;
        handle->player->seqNo = seqNo;
    }
}
