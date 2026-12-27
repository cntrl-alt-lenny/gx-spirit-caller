#include "../game/ov002_effects.h"

extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_GetSlotCounterBelowLimit(int player, int idx);
extern int Ov002_GetSlotType(int player, int slot);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void func_ov002_021d9054(int, int, int);
extern void Ov002_QueueCardActivation(int player, int area, int copy);

void Ov002_UpdateCastleOfDarkIllusions(int player, int slot, int skip) {
    u16 source;
    int side, targetSlot;
    Ov002Slot *entry;
    char *cursor;
    int slotOffset = SLOT_OFFSET(slot);
    int rowOffset = PLAYER_OFFSET(player);
    u32 flags = (u32)data_ov002_022cf0cc + rowOffset;

    if (((*(u32 *)(flags + slotOffset) >> 5) & 1) == 0) {
        return;
    }
    if (Ov002_GetSlotCounterBelowLimit(player, slot) >= 4) {
        return;
    }
    func_ov002_021d9054(player, slot, 1);
    if (skip != 0) {
        return;
    }
    if (((*(u32 *)(flags + slotOffset) >> 6) & 1) != 0) {
        return;
    }
    entry = (Ov002Slot *)((char *)&DUEL + rowOffset + 0x30);
    Ov002_QueueCardActivation(
            player, slot, COPY(((Ov002Slot *)((char *)entry + slotOffset))->card));
    source = (u8)player | ((u8)slot << 8);
    for (side = 0; side < 2; side++) {
        cursor = (char *)(ROW_BYTES(side));
        entry = (Ov002Slot *)((char *)cursor + 0x30);
        for (targetSlot = 0; targetSlot < MONSTER_SLOTS; targetSlot++) {
            if (entry->card.id != 0 && CURSOR_SLOT(cursor).faceUp != 0 &&
                    (((CURSOR_SLOT(cursor).flags >> 1) | (CURSOR_SLOT(cursor).flags >> 2)) & 1) ==
                            0 &&
                    Ov002_GetSlotType(side, targetSlot) == 2 &&
                    Ov002_GetSlotLinkKind(side, targetSlot, player, slot) != 0) {
                Ov002_QueueAddSlotEffect(side, targetSlot, source, 7, 0);
            }
            entry++;
            cursor = cursor + sizeof(Ov002Slot);
        }
    }
}
