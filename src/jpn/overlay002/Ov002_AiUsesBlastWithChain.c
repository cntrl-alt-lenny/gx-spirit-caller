#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiUsesBlastWithChain(Ov002Effect *effect) {
    int slot;

    if (!Ov002_CountFieldCardsIncludingBattle(1 - effect->player)) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(effect->player, GEARFRIED_THE_IRON_KNIGHT, -1)) {
        return 1;
    }
    slot = Ov002_AiPickEquipTarget(effect, effect->player, -1, 0);
    if (slot >= 0) {
        if (Ov002_GetSlotAttack(effect->player, slot) >= 1800) {
            return 1;
        }
    }
    return 0;
}
