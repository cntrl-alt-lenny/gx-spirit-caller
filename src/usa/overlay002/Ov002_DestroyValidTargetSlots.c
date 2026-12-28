#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

/* Destroys the targets that are still there, still fit and still pass the last check. */
int Ov002_DestroyValidTargetSlots(Ov002Effect *effect) {
    int mask = 0;
    int i;
    int location;

    for (i = 0; i < effect->targetCount; i++) {
        if (Ov002_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                if (Ov002_CanEffectDestroySlot(effect, player, slot, 1) != 0) {
                    mask |= 1 << (slot + (player << 4));
                }
            }
        }
    }
    return Ov002_DestroySlots(effect, mask);
}
