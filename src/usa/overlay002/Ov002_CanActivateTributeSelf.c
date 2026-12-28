#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

int Ov002_CanActivateTributeSelf(Ov002Effect *effect) {
    return Ov002_CanTribute(effect->player ^ effect->swapPlayer, effect->player, effect->slot) != 0;
}
