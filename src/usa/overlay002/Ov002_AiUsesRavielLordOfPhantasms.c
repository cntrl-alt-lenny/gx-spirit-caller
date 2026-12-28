#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
extern int Ov002_CountSlotMatches(int player, int cardId);

int Ov002_AiUsesRavielLordOfPhantasms(Ov002Effect *effect) {
    int slot;

    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    slot = effect->slot;
    if (SLOT(effect->player, slot).battlePosition != 0) {
        return 0;
    }
    if (Ov002_PassesAttackRestrictions(effect->player, slot, 1) != 0) {
        return Ov002_CountSlotMatches(effect->player, PHANTASM_TOKEN) > 0;
    }
    return 0;
}
