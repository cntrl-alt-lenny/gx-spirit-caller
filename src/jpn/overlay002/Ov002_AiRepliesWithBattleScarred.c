#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"

extern int  Ov002_IsFieldSpell(int cardId);
extern int  Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int  Ov002_AiScoreByStandbyCost(int player, int slotIndex);

int Ov002_AiRepliesWithBattleScarred(Ov002Effect *effect) {
    int mask;

    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    if (TURN.phase != DRAW_PHASE) {
        return 0;
    }
    if (Ov002_IsFieldSpell(PANDEMONIUM) != 0) {
        return 0;
    }
    mask = Ov002_GetFittingSlotsInCurrentMode(effect);
    return Ov002_AiPickSlotByScore(effect->player, mask, (void *)Ov002_AiScoreByStandbyCost) >= 0;
}
