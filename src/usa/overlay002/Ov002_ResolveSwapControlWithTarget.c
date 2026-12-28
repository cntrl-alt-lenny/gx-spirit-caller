#include "../game/ov002_effect_steps.h"

extern int Ov002_CanChangeControl(int player, int slot, int cardId);
extern void Ov002_QueueRemoveSlotEffect(int player, int slot, int effect, int all);
extern void Ov002_QueueSwapSlots(int player, u16 first, u16 second);

/* This card and the target change sides. Each gets an effect of kind 5 with its new player. */
int Ov002_ResolveSwapControlWithTarget(Ov002Effect *effect) {
    int ownPlayer = effect->player;
    int ownSlot = effect->slot;
    Ov002Slot *own = &DUEL.players[ownPlayer & 1].slots[ownSlot];
    int target;

    if (effect->copy != COPY(own->card)) {
        return 0;
    }
    if (DUEL.players[ownPlayer & 1].slots[ownSlot].faceUp == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &target)) {
        int player, slot, other, otherSlot, high;

        player = effect->player;
        slot = effect->slot;
        high = (int)(u16)target >> 8;
        other = target & 0xff;
        otherSlot = high & 0xff;
        if (player != other && Ov002_CanChangeControl(player, slot, effect->id) &&
                Ov002_CanChangeControl(other, otherSlot, effect->id)) {
            Ov002_QueueRemoveSlotEffect(player, slot, effect->id, 1);
            Ov002_QueueRemoveSlotEffect(other, otherSlot, effect->id, 1);
            Ov002_QueueAddSlotEffect(player, slot, effect->id, 5, (u16)other);
            Ov002_QueueAddSlotEffect(other, otherSlot, effect->id, 5, (u16)player);
            Ov002_QueueSwapSlots(player, (u16)((u8)player | ((u8)slot << 8)),
                    (u16)((u8)other | ((u8)otherSlot << 8)));
        }
    }
    return 0;
}
