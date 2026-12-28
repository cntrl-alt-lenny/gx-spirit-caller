#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);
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
            if (Ov002_GetSlotSpellCounterCount(effect->player, effect->slot) != 0) {
                Ov002_QueueChangeCappedCounters(effect->player, effect->slot, -1);
                Ov002_QueueChangeCappedCounters(player, slot, 1);
            }
        }
    }
    return 0;
}
