#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context) {
    int player = effect->player ^ effect->swapPlayer;
    unsigned int i;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[player & 1].handCount) {
        do {
            if (Ov002_CountListableCards(player, effect->id, i) != 0) {
                return 1;
            }
            i++;
        } while (i < DUEL.players[player & 1].handCount);
    }
    return 0;
}
