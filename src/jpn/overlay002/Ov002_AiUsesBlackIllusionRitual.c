#include "../game/ov002_ai.h"

extern int Ov002_CountMonstersWithFilters(unsigned int side, unsigned int, unsigned int);

int Ov002_AiUsesBlackIllusionRitual(Ov002Effect *effect) {
    return Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
