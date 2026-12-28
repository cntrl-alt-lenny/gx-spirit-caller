#include "../game/ov002_effect_steps.h"

extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);

/* If the start step chose to discard a Spell (discardChoice) and the card is still in its slot,
 * requests 500 damage to the opponent, unless negated. */
int Ov002_ResolveTypeZeroMagicCrusher(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy != COPY(SLOT(effect->player, effect->slot).card)) {
        return 0;
    }
    if (effect->discardChoice != 0) {
        Ov002_DealEffectDamage(effect, 1 - effect->player, 500);
    }
    return 0;
}
