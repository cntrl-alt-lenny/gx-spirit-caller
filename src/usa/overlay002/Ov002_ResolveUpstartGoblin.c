#include "../game/ov002_effect_steps.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"

/* The other player gains the life points only if the draw worked. */
int Ov002_ResolveUpstartGoblin(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_QueueEffectDraw(effect->player, 1) != 0) {
        Ov002_QueueGainLifePoints(1 - effect->player, 1000);
    }
    return 0;
}
