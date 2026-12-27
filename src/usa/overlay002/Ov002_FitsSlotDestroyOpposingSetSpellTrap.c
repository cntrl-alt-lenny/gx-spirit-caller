#include "../game/ov002_effect_rows.h"

extern int Ov002_IsTrapMonster(int player, int);

int Ov002_FitsSlotDestroyOpposingSetSpellTrap(SourceEffect *effect, int player, int targetSlot) {
    int playerOffset = (player & 1) * PLAYER_BYTES;
    int slotOffset = targetSlot * SLOT_BYTES;
    SlotId *slot = (SlotId *)(data_ov002_022cf08c + playerOffset + FIRST_SLOT_OFFSET + slotOffset);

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
    if (*(unsigned short *)(data_ov002_022cf0c4 + playerOffset + slotOffset) != 0) {
        return 0;
    }
    if (func_ov002_021c1e10(effect, player, targetSlot) == 0) {
        return 0;
    }
    return func_ov002_021c1fa4(effect, player, targetSlot, 1) != 0;
}
