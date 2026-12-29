#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndPlayerSetInitialVolume(SndHandle *handle, unsigned char b) {
    SndSeqPlayer *player = handle->player;

    if (player != 0) {
        player->initialVolume = b;
    }
}
