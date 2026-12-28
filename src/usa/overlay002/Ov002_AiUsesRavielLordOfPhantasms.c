#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned short gOv002_Duel_BattlePosition[];
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
extern int Ov002_CountSlotMatches(int self, int arg2);

int Ov002_AiUsesRavielLordOfPhantasms(Ov002Effect *effect) {
    int playerOffset, slot;

    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    playerOffset = (effect->player & 1) * (int)sizeof(Ov002Player);
    slot = effect->slot;
    if (*(unsigned short *)((char *)gOv002_Duel_BattlePosition + playerOffset + slot * 20) != 0) {
        return 0;
    }
    if (Ov002_PassesAttackRestrictions(effect->player, slot, 1) != 0) {
        return Ov002_CountSlotMatches(effect->player, PHANTASM_TOKEN) > 0;
    }
    return 0;
}
