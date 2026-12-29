#include "../game/ov002_effect_rows.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_target_monster.h"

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
    /* Keep the byte offset for faceUp to match the indexed load. */
    if (*(u16 *)(gOv002_Duel_SlotActive + playerOffset + slotOffset) == 0) {
        return 0;
    }
    if (effect->statStored != 0) {
        return effect->targets[0] == Ov002_GetSlotAttack(player, targetSlot);
    }
    return 1;
}
