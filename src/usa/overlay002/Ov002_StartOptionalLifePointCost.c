#include "../game/ov002_effect_steps.h"

extern int Ov002_GetLifePointCost(Ov002Effect *card);
extern int Ov002_StartOptionalActivation(void *effect, int previous);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

int Ov002_StartOptionalLifePointCost(Ov002Effect *effect, int previous) {
    int player = effect->player ^ effect->swapPlayer;
    int n = Ov002_GetLifePointCost(effect);
    int r;

    if (*(int *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player)) <= n) {
        return -1;
    }
    r = Ov002_StartOptionalActivation(effect, previous);
    if (r == 1) {
        Ov002_QueueLoseLifePointsAsCost(player, n);
    }
    return r;
}
