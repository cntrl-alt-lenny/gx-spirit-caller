#include "../game/ov002_ai.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesBlackIllusionRitual(Ov002Effect *effect) {
    return Ov002_CountMonstersWithFilters(1 - effect->player, 1, 0) > 0;
}
