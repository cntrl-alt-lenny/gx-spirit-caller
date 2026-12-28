#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);

/* The player gets an effect even if the card was negated. If it was not, and the target is still
 * there, it tries to give the target one that names the player. */
int Ov002_ResolveSoulExchange(Ov002Effect *effect) {
    int target;

    Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
        goto done;
    }
    target = Ov002_GetTargetSlot(effect, 0);
    Ov002_TryAddSlotEffect(effect, target & 0xff, ((u16)target >> 8) & 0xff, effect->id, 1,
            effect->player);

done:
    return 0;
}
