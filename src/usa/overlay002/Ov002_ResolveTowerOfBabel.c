#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);

/* Destroys itself and damages the player that the card's effect value names. */
int Ov002_ResolveTowerOfBabel(Ov002Effect *effect) {
    int side = Ov002_GetSlotEffectValue(effect->player, effect->slot, effect->id);

    Ov002_DestroySlotByCardId(effect->player, effect->slot, 0, 0);
    if (side >= 0) {
        Ov002_DealEffectDamage(effect, side, 3000);
    }
    return 0;
}
