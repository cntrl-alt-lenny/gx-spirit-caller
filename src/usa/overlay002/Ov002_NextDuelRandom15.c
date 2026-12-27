#include "../game/ov002_turn.h"

int Ov002_NextDuelRandom15(void) {
    u32 seed = TURN.randomSeed;

    seed = seed * 0x343fd + 0x269ec3;
    TURN.randomSeed = seed;
    return (seed >> 16) & 0x7fff;
}
