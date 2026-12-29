#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_leave_field.h"

/* Destroys itself and damages the player that the card's effect value names. */
int Ov002_ResolveTowerOfBabel(Ov002Effect *effect) {
    int side = Ov002_GetSlotEffectValue(effect->player, effect->slot, effect->id);

    Ov002_DestroySlotBySourceId(effect->player, effect->slot, 0, 0);
    if (side >= 0) {
        Ov002_DealEffectDamage(effect, side, 3000);
    }
    return 0;
}
