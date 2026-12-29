#include "../game/ov002_effect_rows.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotDestroyOpposingSetSpellTrap(Ov002Effect *effect, int player, int targetSlot) {
    int playerOffset = (player & 1) * PLAYER_BYTES;
    int slotOffset = targetSlot * SLOT_BYTES;
    SlotId *slot = (SlotId *)(gOv002_Duel + playerOffset + FIRST_SLOT_OFFSET + slotOffset);

    if (slot->id == 0) {
        return 0;
    }
    if (player == effect->player) {
        return 0;
    }
    if (targetSlot < MONSTER_SLOTS) {
        if (Ov002_IsTrapMonster(player, targetSlot) == 0) {
            return 0;
        }
    }
    /* Keep the byte offset for faceUp to match the indexed load. */
    if (*(unsigned short *)(gOv002_Duel_SlotActive + playerOffset + slotOffset) != 0) {
        return 0;
    }
    if (Ov002_CanTargetSlot(effect, player, targetSlot) == 0) {
        return 0;
    }
    return Ov002_CanEffectDestroySlot(effect, player, targetSlot, 1) != 0;
}
