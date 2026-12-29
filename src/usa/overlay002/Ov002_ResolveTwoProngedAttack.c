#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

/* Needs exactly three targets, and destroys them only if all three are still there. */
int Ov002_ResolveTwoProngedAttack(Ov002Effect *effect) {
    int i;
    int location;
    int mask;

    if (effect->choiceCount == 3) {
        mask = 0;
        for (i = 0; i < effect->choiceCount; i++) {
            if (Ov002_IsTargetStillThere(effect, i, &location) != 0) {
                int player = location & 0xff;
                int slot = ((u16)location >> 8) & 0xff;
                if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                    mask |= 1 << (slot + (player << 4));
                }
            }
        }
        if (Ov002_CountSetBits(mask) == 3) {
            Ov002_DestroySlots(effect, mask);
        }
    }
    return 0;
}
