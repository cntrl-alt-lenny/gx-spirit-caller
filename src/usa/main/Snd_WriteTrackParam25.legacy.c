/* Sets parameter 25 (one byte) of the tracks in trackMask of a sound player. */

#include "../game/sequence_player.h"
#include "../game/sound_commands.h"

void Snd_WriteTrackParam25(int playerNumber, int trackMask, int value) {
    SNDi_SetTrackParam(playerNumber, trackMask, 25, value, 1);
}
