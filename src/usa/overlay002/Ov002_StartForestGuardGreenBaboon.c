#include "../game/ov002_chain.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_GetLifePointCost(Ov002Effect *effect);
extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

int Ov002_StartForestGuardGreenBaboon(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int player = effect->player ^ effect->swapPlayer;
    int cost = Ov002_GetLifePointCost(effect);
    int result;

    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return -1;
    }
    if (DUEL.players[player & 1].lifePoints <= cost) {
        return -1;
    }
    result = Ov002_StartOptionalActivation(effect, (Ov002Effect *)context);
    if (result == 1) {
        Ov002_QueueLoseLifePointsAsCost(player, cost);
    }
    return result;
}
