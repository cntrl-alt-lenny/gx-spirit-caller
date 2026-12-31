#include "../game/sequence_player.h"
#include "../game/library_objects.h"

/* Gives `value` to Snd_WriteTrackParam25 for the tracks in `trackMask` of the player behind `handle`, if
 * it has one. */
void Snd_SetHandleTrackParam25(SndHandle *handle, unsigned int trackMask, int value) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    Snd_WriteTrackParam25(player->playerNo, trackMask, value);
}
