#include "../game/ov002_ai.h"
#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesCard6772(Ov002Effect *effect) {
    return Ov002_CountSlotMatches(effect->player, ELEMENTAL_HERO_NEOS) == 0;
}
