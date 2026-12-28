#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_TryChangePosition(Ov002Effect *effect, int player, int slot,
        int toggleFace, int minFlipKind);
/* Queues a counter increment when increment is set, else a reset. */
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

/* Tries to change the target's position. Whether or not that happened, counts a use if the source
 * card is still the same copy, and requests its destruction on the third. */
int Ov002_ResolveSparkBlaster(Ov002Effect *effect) {
    int player, slot;
    int pair;
    Ov002Slot *slots;

    if (effect->effectNegated == 0 && Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        pair = Ov002_GetTargetSlot(effect, 0);
        player = pair & 0xff;
        slot = ((u16)pair >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_TryChangePosition(effect, player, slot, 0, 1);
        }
    }
    slots = DUEL.players[effect->player & 1].slots;
    if (effect->copy != COPY(slots[effect->slot].card)) {
        return 0;
    }
    Ov002_QueueIncrementOrResetSlotCounter(effect->player, effect->slot, 1);
    if (Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot) + 1 >= 3) {
        Ov002_DestroySlotByCardId(effect->player, effect->slot, 0, 0);
    }
    return 0;
}
