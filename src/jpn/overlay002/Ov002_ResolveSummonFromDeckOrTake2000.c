#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveSummonFilteredDeckChoice(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

/* targets[3] is set at step 0x7e, where the chosen card is summoned. If that step never came, the
 * player takes 2000 damage at the end. */
int Ov002_ResolveSummonFromDeckOrTake2000(Ov002Effect *effect, Ov002Effect *previous) {
    int result;

    result = Ov002_ResolveSummonFilteredDeckChoice(effect, previous);
    if (EFFECTS.resolveResult == 0x7e) {
        effect->targets[3] = 1;
    }
    if (result == 0 && effect->targets[3] == 0) {
        Ov002_DealEffectDamage(effect, effect->player, 2000);
    }
    return result;
}
