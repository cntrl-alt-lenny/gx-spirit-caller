#include "../game/ov002_effect_steps.h"

extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot);
extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern unsigned int Ov002_CountSetBits(unsigned int bits);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter,
        u16 value);

/* Tries to give the target 1000 for each slot in the mask that the destruction returns, if it is
 * still there and still fits. */
int Ov002_ResolveOjamuscle(Ov002Effect *effect) {
    int mask = Ov002_GetSlotMaskWhere(effect,
            (Ov002SlotTest)Ov002_FitsSlotFaceUpMonsterForMassDestruction);
    int destroyed = Ov002_DestroySlots(effect, mask);

    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        int target = Ov002_GetTargetSlot(effect, 0);
        int player = target & 0xff;
        u16 location = (u16)target;
        int slot = (location >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            int total = Ov002_CountSetBits(destroyed) * 1000;
            u16 value = (u16)total;

            Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 3, value);
        }
    }
    return 0;
}
