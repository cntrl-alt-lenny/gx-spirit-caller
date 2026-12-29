#include "../game/ov002_chain.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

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
