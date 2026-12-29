#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

/* Returns -1 if paying would leave no life points. Else the player may refuse, or pays. */
int Ov002_StartOptionalLifePointCost(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player ^ effect->swapPlayer;
    int cost = Ov002_GetLifePointCost(effect);
    int result;

    if (DUEL.players[player & 1].lifePoints <= cost) {
        return -1;
    }
    result = Ov002_StartOptionalActivation(effect, previous);
    if (result == 1) {
        Ov002_QueueLoseLifePointsAsCost(player, cost);
    }
    return result;
}
