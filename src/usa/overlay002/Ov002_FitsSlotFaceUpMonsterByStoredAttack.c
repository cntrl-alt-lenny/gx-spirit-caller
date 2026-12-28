#include "../game/ov002_effect_rows.h"

extern int Ov002_GetSlotAttack(int player, int slot);

int Ov002_FitsSlotFaceUpMonsterByStoredAttack(Ov002Effect *effect, int player, int targetSlot) {
    SlotId *slot;
    int playerOffset, slotOffset;

    if (targetSlot >= MONSTER_SLOTS) {
        return 0;
    }
    playerOffset = (player & 1) * PLAYER_BYTES;
    slotOffset = targetSlot * SLOT_BYTES;
    slot = (SlotId *)(gOv002_Duel + playerOffset + FIRST_SLOT_OFFSET + slotOffset);

    if (slot->id == 0) {
        return 0;
    }
    if (*(u16 *)(gOv002_Duel_SlotActive + playerOffset + slotOffset) == 0) {
        return 0;
    }
    if (effect->statStored != 0) {
        return effect->targets[0] == Ov002_GetSlotAttack(player, targetSlot);
    }
    return 1;
}
