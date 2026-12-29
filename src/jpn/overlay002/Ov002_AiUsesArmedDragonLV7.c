#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesArmedDragonLV7(Ov002Effect *effect) {
    if (Ov002_CountInHand(effect->player, ARMED_DRAGON_LV10) != 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 1;
}
