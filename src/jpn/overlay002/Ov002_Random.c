#include "../game/ov002_duel.h"

unsigned int Ov002_Random(unsigned int upperBound) {
    return (upperBound * Ov002_NextDuelRandom15()) >> 15;
}
