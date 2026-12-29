#include "../game/sound_playback.h"
#include "../game/sound_state.h"

unsigned int Sound_GetRandomValue(void) {
    unsigned int value = (gSound.seedHigh << 31) | (gSound.seedLow >> 1);

    gSound.seedHigh = gSound.seedHigh + (gSound.seedHigh + (gSound.seedLow & 1));
    value ^= gSound.seedLow << 12;
    value ^= value >> 20;
    gSound.seedLow = value;
    return gSound.seedLow;
}
