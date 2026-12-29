#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int player = effect->player ^ effect->swapPlayer;
    int count = Ov002_GetEffectDrawCount(effect);

    if (effect->id == 0x19c7 || effect->id == 0x1a63) {
        player = 1 - effect->player;
    }
    if (count > 0) {
        Ov002_QueueEffectDraw(player, count);
    }
    return 0;
}
