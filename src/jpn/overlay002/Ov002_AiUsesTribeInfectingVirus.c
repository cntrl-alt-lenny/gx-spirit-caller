#include "../game/ov002_ai.h"

extern int func_ov002_02281964(unsigned int player);
extern int Ov002_CountMonstersWithFilters(unsigned int side, unsigned int, unsigned int);

int Ov002_AiUsesTribeInfectingVirus(Ov002Effect *effect) {
    if (func_ov002_02281964(effect->player)) {
        return Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
    }
    return 0;
}
