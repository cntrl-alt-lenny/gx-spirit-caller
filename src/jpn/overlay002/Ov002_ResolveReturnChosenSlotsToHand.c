#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);

int Ov002_ResolveReturnChosenSlotsToHand(Ov002Effect *effect) {
    int k, mask;
    int target;

    k = mask = 0;
    for (; k < effect->targetCount; k++) {
        if (Ov002_IsTargetStillThere(effect, k, &target) != 0) {
            int highByte = (int)(unsigned short)target >> 8;
            int targetPlayer = target & 0xff;
            int targetSlot = highByte & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, targetPlayer, targetSlot) != 0) {
                int shiftAmt = targetSlot + targetPlayer * 16;
                mask |= 1 << shiftAmt;
            }
        }
    }
    Ov002_ReturnSlotsToHand(effect, mask);
    return 0;
}
