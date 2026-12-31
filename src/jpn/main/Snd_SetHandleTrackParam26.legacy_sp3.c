#include "../game/sequence_player.h"
#include "../game/library_objects.h"

/* Gives `value` to Snd_WriteTrackParam26 for the tracks in `trackMask` of the player behind `handle`, if
 * it has one. */
void Snd_SetHandleTrackParam26(SndHandle *handle, unsigned int trackMask, int value) {
    SndSeqPlayer *player = handle->player;

    if (player == 0) {
        return;
    }
    Snd_WriteTrackParam26(player->playerNo, trackMask, value);
}
