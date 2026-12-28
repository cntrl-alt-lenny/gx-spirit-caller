#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot, int toggleFace,
        int minFlipKind);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_TributeSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ResolveSpecialSummonFromHand(Ov002Effect *effect, Ov002Effect *previous);

/* Tries to change the position of each target and goes on even if that fails. Then tributes the
 * first, if it can be, and Special Summons from the hand. */
int Ov002_ResolveBubbleShuffle(Ov002Effect *effect, Ov002Effect *previous) {
    int i;
    int target;
    int player, slot;
    int result;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        for (i = 0; i < effect->choiceCount; i++) {
            if (Ov002_IsTargetStillThere(effect, i, 0)) {
                target = Ov002_GetTargetSlot(effect, i);
                if (Ov002_EffectStillFitsSlot(effect, target & 0xff,
                            ((u16)target >> 8) & 0xff) == 0) {
                    return 0;
                }
            } else {
                return 0;
            }
        }
        for (i = 0; i < effect->choiceCount; i++) {
            target = Ov002_GetTargetSlot(effect, i);
            Ov002_TryChangePosition(effect, target & 0xff, ((u16)target >> 8) & 0xff, 0, 0);
        }
        return 0x7f;
    case 0x7f:
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_IsSlotUnaffectedByEffect(effect, player, slot) != 0) {
            return 0;
        }
        if (Ov002_CanTribute(effect->player, player, slot) == 0) {
            return 0;
        }
        Ov002_TributeSlot(effect, player, slot);
        return 0x7e;
    default:
        /* The summon's step numbers are two above this function's. */
        EFFECTS.resolveResult += 2;
        result = Ov002_ResolveSpecialSummonFromHand(effect, previous);
        return result != 0 ? result - 2 : 0;
    }
}
