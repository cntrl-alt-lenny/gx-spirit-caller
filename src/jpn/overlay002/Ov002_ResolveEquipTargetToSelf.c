#include "../game/ov002_effect_rows.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

extern void Ov002_QueueLinkSlots(int player, u16 source, u16 target, int kind);

int Ov002_ResolveEquipTargetToSelf(Ov002Effect *effect) {
    int packed;
    int player, slot, freeSlot, otherPlayer;
    int playerOffset, slotOffset;

    if (effect->effectNegated) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, &packed)) {
        player = (u8)packed;
        slot = (u8)((u16)packed >> 8);
        if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
            freeSlot = Ov002_FindFreeSpellZone(effect->player);
            playerOffset = (effect->player & 1) * PLAYER_BYTES;
            slotOffset = effect->slot * SLOT_BYTES;
            if (((SlotId *)((int)(gOv002_Duel + playerOffset) + slotOffset +
                    FIRST_SLOT_OFFSET))->id &&
                    /* Keep the byte offset for faceUp to match the indexed load. */
                    *(u16 *)(gOv002_Duel_SlotActive + playerOffset + slotOffset) && freeSlot >= 0) {
                otherPlayer = 1 - player;
                Ov002_MoveSlotByEffect(effect, player, slot, otherPlayer, freeSlot);
                if (effect->id == 0x15d8) {
                    Ov002_QueueLinkSlots(effect->player, (u16)((u8)effect->player | ((u8)freeSlot <<
                            8)), (u16)((u8)effect->player | ((u8)effect->slot << 8)), 10);
                } else {
                    Ov002_QueueSetSlotFlag(otherPlayer, freeSlot, 9, 1);
                    Ov002_QueueLinkSlots(effect->player, (u16)((u8)effect->player | ((u8)freeSlot <<
                            8)), (u16)((u8)effect->player | ((u8)effect->slot << 8)), 13);
                }
            } else {
                Ov002_SendSlotToGrave(effect, player, slot);
            }
        }
    }
    return 0;
}
