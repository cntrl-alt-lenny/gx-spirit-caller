#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiRepliesWithBattleScarred(Ov002Effect *effect) {
    int mask;

    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    if (TURN.phase != DRAW_PHASE) {
        return 0;
    }
    if (Ov002_IsCurrentFieldSpell(PANDEMONIUM) != 0) {
        return 0;
    }
    mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    return Ov002_AiPickSlotByScore(effect->player, mask, (void *)Ov002_AiScoreByStandbyCost) >= 0;
}
