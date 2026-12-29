#include "../game/sequence_player.h"
#include "../game/library_objects.h"

extern void Snd_WriteTrackPan(int player, unsigned int trackMask, int value);

void Snd_SetHandleTrackPan(SndHandle *handle, unsigned int trackMask, int pan) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    Snd_WriteTrackPan(player->playerNo, trackMask, pan);
}
