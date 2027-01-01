#include "../game/ov002_ai.h"
#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesMetalmorph(Ov002Effect *effect) {
    return Ov002_CountActiveCardsOf(effect->player, RED_EYES_B_DRAGON, ~0) > 0;
}
