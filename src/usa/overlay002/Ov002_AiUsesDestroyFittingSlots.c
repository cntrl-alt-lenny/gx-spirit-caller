#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_prediction.h"

extern int  Card_GetAttack(int id);

int Ov002_AiUsesDestroyFittingSlots(Ov002Effect *effect) {
    int attack;

    if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountInHand(effect->player, 0x18e8) != 0) {
        return 0;
    }
    {
        int player = effect->player;
        attack = Card_GetAttack(effect->id);
        if (DUEL.players[(1 - player) & 1].lifePoints <= attack) {
            if (Ov002_CanStillEnterBattlePhase(player) != 0) {
                return 1;
            }
        }
    }
    if (Ov002_PassesAttackRestrictions(effect->player, effect->slot, 1) == 0) {
        return 1;
    }
    return Ov002_AiCompareBoards(effect->player) <= 0;
}
