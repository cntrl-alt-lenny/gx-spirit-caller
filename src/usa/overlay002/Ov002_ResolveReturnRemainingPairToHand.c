#include "../game/ov002_effect_steps.h"

extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);

/* Only runs when choiceCount is 2, the number of targets to test. */
int Ov002_ResolveReturnRemainingPairToHand(Ov002Effect *effect) {
    int mask;
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    if (effect->choiceCount != 2) {
        goto done;
    }
    mask = 0;
    for (i = 0; i < effect->choiceCount; i++) {
        int target = Ov002_GetTargetSlot(effect, i);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;

        if (Ov002_IsTargetStillThere(effect, i, 0) != 0) {
            mask |= 1 << (slot + (player << 4));
        }
    }
    Ov002_ReturnSlotsToHand(effect, mask);
done:
    return 0;
}
