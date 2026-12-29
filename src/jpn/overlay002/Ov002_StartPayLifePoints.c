#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int cost = Ov002_GetLifePointCost(effect);

    Ov002_QueueLoseLifePointsAsCost(effect->player ^ effect->swapPlayer, cost);
    return 1;
}
