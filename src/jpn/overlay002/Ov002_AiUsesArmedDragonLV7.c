#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_AiCountPriorityMonsterTargets(Ov002Effect *effect, int player, int unused2);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);

int Ov002_AiUsesArmedDragonLV7(Ov002Effect *effect) {
    if (Ov002_CountInHand(effect->player, ARMED_DRAGON_LV10) != 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 1;
}
