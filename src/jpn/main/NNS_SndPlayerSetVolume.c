#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndPlayerSetVolume(SndHandle *handle, int b) {
    SndSeqPlayer *player = handle->player;

    if (player != 0) {
        player->volume = b;
    }
}
