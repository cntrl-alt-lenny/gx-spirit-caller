#include "../game/ov002_effect.h"

extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern int Ov002_ResolveReplaceFieldSpell(Ov002Effect *effect, Ov002Effect *unusedPrevious);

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
