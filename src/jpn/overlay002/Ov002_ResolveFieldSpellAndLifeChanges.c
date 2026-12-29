#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_resolve.h"

/* Activation tries to replace the field and heals both players. A trigger deals damage. */
int Ov002_ResolveFieldSpellAndLifeChanges(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        Ov002_ResolveReplaceFieldSpell(effect, previous);
        Ov002_QueueGainLifePoints(effect->player, 600);
        Ov002_QueueGainLifePoints(1 - effect->player, 600);
    } else {
        Ov002_DealEffectDamage(effect, 1 - (effect->player ^ effect->swapPlayer), 100);
    }
    return 0;
}
