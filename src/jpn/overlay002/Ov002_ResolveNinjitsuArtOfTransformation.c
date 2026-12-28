#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);

/* After a summon the common steps return 1 and leave the monster's zone in targetIndex. Then the
 * monster gets a link to this card: kind 7 with parameter 1. */
int Ov002_ResolveNinjitsuArtOfTransformation(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult != 1) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    } else {
        u32 player = effect->player;
        u8 slot = (u8)effect->slot;
        u16 source = (u16)((u8)player | (slot << 8));

        Ov002_QueueAddSlotEffect(player, EFFECTS.targetIndex, source, 0x17, 0);
        return 0;
    }
}
