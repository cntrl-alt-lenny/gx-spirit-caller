#include "../game/ov002_ai.h"

extern int Ov002_CountSpellsAndTrapsWithFilters(unsigned int player, unsigned int, unsigned int one,
        unsigned int extra);

int Ov002_AiUsesElementalHeroTempest(Ov002Effect *effect) {
    return Ov002_CountSpellsAndTrapsWithFilters(effect->player, 0, 1, 0) > 0;
}
