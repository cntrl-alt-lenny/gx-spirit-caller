/* Scale a 16-bit random value by n and take the upper half of the product. */

#include "../game/sound_playback.h"

unsigned int Sound_GetRandomBelow(int n) {
    if (n <= 1) {
        return 0;
    }
    return ((unsigned int)n * (unsigned short)Sound_GetRandomValue()) >> 16;
}
