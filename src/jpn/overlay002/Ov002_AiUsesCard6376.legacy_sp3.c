#include "../game/ov002_ai.h"

extern int Ov002_CountFittingSlotsOf(int effect, int player);
extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_PassesAttackRestrictions(int, int slot, int mode);
extern int Ov002_AiCompareBoards(int player);

int Ov002_AiUsesCard6376(Ov002Effect *effect) {
    int side = effect->player;
    int index = (1 - side) & 1;

    if (Ov002_CountFittingSlotsOf((int)effect, 1 - side) + DUEL.players[index].handCount == 0) {
        return 0;
    }
    if (DUEL.players[index].lifePoints <= 0xb54) {
        if (Ov002_CanStillEnterBattlePhase(side) != 0) {
            return 1;
        }
    }
    if (Ov002_PassesAttackRestrictions(effect->player, effect->slot, 1) == 0) {
        return 1;
    }
    return Ov002_AiCompareBoards(effect->player) <= 0;
}
