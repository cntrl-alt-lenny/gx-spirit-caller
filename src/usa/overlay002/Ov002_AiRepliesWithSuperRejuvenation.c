#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountSlotEffectsByKind(int player, int slot, int effectId, int kind);

int Ov002_AiRepliesWithSuperRejuvenation(Ov002Effect *effect) {
    return Ov002_CountSlotEffectsByKind(effect->player, PLAYER_EFFECTS, SUPER_REJUVENATION, 2) > 0;
}
