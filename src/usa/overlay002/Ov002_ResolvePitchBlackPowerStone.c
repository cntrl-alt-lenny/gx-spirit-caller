#include "../game/ov002_effect_steps.h"

extern int func_ov002_021b9d20(int arg0, int arg1);
extern void func_ov002_021d90f0(int a, int b, int c);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);

/* Move one counter from this card to the target. targets[2] is the answer that
 * Ov002_StartOfferEffectAndApplyCost stored: 0 if the effect is not used now. */
int Ov002_ResolvePitchBlackPowerStone(Ov002Effect *effect) {
    int target, player, slot;

    if (effect->targets[2] == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        target = Ov002_GetTargetSlot(effect, 0);
        player = target & 0xff;
        slot = ((u16)target >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            if (func_ov002_021b9d20(effect->player, effect->slot) != 0) {
                func_ov002_021d90f0(effect->player, effect->slot, -1);
                func_ov002_021d90f0(player, slot, 1);
            }
        }
    }
    return 0;
}
