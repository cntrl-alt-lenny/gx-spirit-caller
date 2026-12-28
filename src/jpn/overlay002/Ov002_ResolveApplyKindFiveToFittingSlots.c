#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);

/* Adds a slot effect of kind 5, with the effect's player as its value, to every fitting monster. */
int Ov002_ResolveApplyKindFiveToFittingSlots(Ov002Effect *effect) {
    int player;
    int slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 5, effect->player);
            }
        }
    }
    return 0;
}
