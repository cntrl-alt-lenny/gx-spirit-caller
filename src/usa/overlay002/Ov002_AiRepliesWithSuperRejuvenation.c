#include "../game/ov002_ai.h"
#include "game/card_ids.h"
#include "../game/ov002_slot_effects.h"

int Ov002_AiRepliesWithSuperRejuvenation(Ov002Effect *effect) {
    return Ov002_CountSlotEffectsByKind(effect->player, PLAYER_EFFECTS, SUPER_REJUVENATION, 2) > 0;
}
