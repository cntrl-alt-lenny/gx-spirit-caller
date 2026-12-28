#include "../game/ov002_effect_steps.h"

extern int Ov002_GetLifePointCost(Ov002Effect *effect);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int cost = Ov002_GetLifePointCost(effect);

    Ov002_QueueLoseLifePointsAsCost(effect->player ^ effect->swapPlayer, cost);
    return 1;
}
