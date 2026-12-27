#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotEffectsByKind(unsigned int player, unsigned int slot,
        unsigned int effectId,
        unsigned int kind);

int Ov002_AiRepliesWithSuperRejuvenation(Ov002Effect *effect) {
    return Ov002_CountSlotEffectsByKind(effect->player, PLAYER_EFFECTS, SUPER_REJUVENATION, 2) > 0;
}
