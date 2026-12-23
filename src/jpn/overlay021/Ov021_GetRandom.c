#include "../game/ov021_core.h"

/* The next random number, 0 to 0x7fff, by the formula of Microsoft's rand(). */
int Ov021_GetRandom(PairGame *game) {
    u32 seed = game->seed;

    seed = seed * 0x343fd + 0x269ec3;
    game->seed = seed;
    return (seed >> 16) & 0x7fff;
}
