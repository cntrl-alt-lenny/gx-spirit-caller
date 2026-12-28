#include "../game/ov002_effect.h"

extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
/* The second argument is still in r1 at the call: the original keeps r1 free
 * for it, although the callee's own body never reads it. */
extern int Ov002_ResolveReplaceFieldSpell(Ov002Effect *effect, Ov002Effect *arg1);
int Ov002_ResolveFieldSpellAndLifeChanges(Ov002Effect *card, Ov002Effect *arg1) {
    if (card->category == 0) {
        Ov002_ResolveReplaceFieldSpell(card, arg1);
        Ov002_QueueGainLifePoints(card->player, 600);
        Ov002_QueueGainLifePoints(1 - card->player, 600);
    } else {
        Ov002_DealEffectDamage(card, 1 - (card->player ^ card->swapPlayer), 100);
    }
    return 0;
}
