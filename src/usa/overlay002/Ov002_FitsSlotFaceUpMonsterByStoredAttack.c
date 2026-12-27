#include "../game/ov002_effect_rows.h"

extern int Ov002_GetSlotAttack(int player, int);

int Ov002_FitsSlotFaceUpMonsterByStoredAttack(SourceEffect *effect, int player, int targetSlot) {
    SlotId *slot;
    int playerOffset, slotOffset;

    if (targetSlot >= MONSTER_SLOTS) {
        return 0;
    }
    playerOffset = (player & 1) * PLAYER_BYTES;
    slotOffset = targetSlot * SLOT_BYTES;
    slot = (SlotId *)(data_ov002_022cf08c + playerOffset + FIRST_SLOT_OFFSET + slotOffset);

    if (slot->id == 0) {
        return 0;
    }
    if (*(u16 *)(data_ov002_022cf0c4 + playerOffset + slotOffset) == 0) {
        return 0;
    }
    if ((((unsigned)effect->counts << 16) >> 24) != 0) {
        return effect->firstTarget == Ov002_GetSlotAttack(player, targetSlot);
    }
    return 1;
}
