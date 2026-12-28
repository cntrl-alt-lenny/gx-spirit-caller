#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

/* i and location have to be declared before mask to match. */
int Ov002_ResolveDestroyUpToTwoTargets(Ov002Effect *effect) {
    int i;
    int location;
    int mask = 0;

    for (i = 0; i < 2; i++) {
        if (Ov002_IsTargetStillThere(effect, i, &location) != 0) {
            int player = location & 0xff;
            int slot = ((u16)location >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                mask |= 1 << (slot + (player << 4));
            }
        }
    }
    Ov002_DestroySlots(effect, mask);
    return 0;
}
