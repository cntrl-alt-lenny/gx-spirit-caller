/* The volatile read copies the seed back from the first store. */

#include "../game/sound_playback.h"
#include "../game/sound_state.h"

void Sound_SetRandomSeed(int seed) {
    gSound.seedHigh = seed;
    gSound.seedLow = gSound.seedHigh;
}
