#include "../game/ov002_effect_steps.h"

extern int Ov002_CountActiveCards(int id);
extern int Ov002_CanSpecialSummon(int);

int Ov002_CanActivateFusionFromList(Ov002Effect *effect) {
    unsigned int swapPlayer = effect->swapPlayer;
    unsigned int player = effect->player ^ swapPlayer;
    int (*canSummon)(int) = (int (*)(int))Ov002_CanSpecialSummon;

    if (canSummon(player) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(NON_FUSION_AREA) != 0) {
        return 0;
    }
    if ((int)player == DUEL_INFO.localPlayer) {
        TURN.unkd80 = 14;
    }
    if (Ov002_CountListableCards(player, effect->id, 0) == 0) {
        return 0;
    }
    return 1;
}
