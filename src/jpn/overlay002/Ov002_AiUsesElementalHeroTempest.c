#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesElementalHeroTempest(Ov002Effect *effect) {
    return Ov002_CountSpellsAndTrapsWithFilters(effect->player, 0, 1, 0) > 0;
}
