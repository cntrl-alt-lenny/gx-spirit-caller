#include "../game/ov002_effects.h"

enum { TYPE_ZOMBIE = 2 };

extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern void Ov002_QueueCardActivation(int player, int area, int copy);

/* In the Standby Phase, up to four times: counts the turn, then links the castle once more to every
 * face-up Zombie (flag bits 1 and 2 clear) that already has a link to it. Without flag 5 the castle
 * does nothing. With skip or flag 6 only the turn counts. */
void Ov002_UpdateCastleOfDarkIllusions(int player, int slot, int skip) {
    u16 source;
    int side, targetSlot;
    Ov002Slot *entry;
    char *cursor;
    int slotOffset = SLOT_OFFSET(slot);
    int rowOffset = PLAYER_OFFSET(player);
    u32 rowFlags = (u32)gOv002_Duel_SlotFlags + rowOffset;

    if (((*(u32 *)(rowFlags + slotOffset) >> 5) & 1) == 0) {
        return;
    }
    if (Ov002_GetSlotCounterBelowLimit(player, slot) >= 4) {
        return;
    }
    Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
    if (skip != 0) {
        return;
    }
    if (((*(u32 *)(rowFlags + slotOffset) >> 6) & 1) != 0) {
        return;
    }
    entry = &CURSOR_SLOT((char *)&DUEL + rowOffset);
    Ov002_QueueCardActivation(player, slot,
            COPY(((Ov002Slot *)((char *)entry + slotOffset))->card));
    source = (u8)player | ((u8)slot << 8);
    for (side = 0; side < 2; side++) {
        cursor = ROW_BYTES(side);
        entry = &CURSOR_SLOT(cursor);
        for (targetSlot = 0; targetSlot < MONSTER_SLOTS; targetSlot++) {
            if (entry->card.id != 0 && CURSOR_SLOT(cursor).faceUp != 0 &&
                    (((CURSOR_SLOT(cursor).flags >> 1) | (CURSOR_SLOT(cursor).flags >> 2)) & 1) ==
                            0 &&
                    Ov002_GetSlotType(side, targetSlot) == TYPE_ZOMBIE &&
                    Ov002_GetSlotLinkKind(side, targetSlot, player, slot) != 0) {
                Ov002_QueueAddSlotEffect(side, targetSlot, source, 7, 0);
            }
            entry++;
            cursor = cursor + sizeof(Ov002Slot);
        }
    }
}
