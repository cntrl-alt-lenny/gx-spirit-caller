#include "../game/sound_commands.h"

void SND_SetTrackVolume(int playerNumber, int trackMask, int value) {
    SNDi_SetTrackParam(playerNumber, trackMask, 10, value, 2);
}
