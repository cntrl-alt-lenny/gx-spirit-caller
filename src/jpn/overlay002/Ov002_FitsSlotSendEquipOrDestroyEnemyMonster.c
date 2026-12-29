#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_target_monster.h"

int Ov002_FitsSlotSendEquipOrDestroyEnemyMonster(Ov002Effect *self, int player, int idx) {
    if (self->targets[1] != 0) {
        return Ov002_FitsSlotDestroyOpposingMonsterTarget(self, player, idx);
    }
    if (player != self->player) {
        return 0;
    }
    if (idx < 5) {
        return 0;
    }
    if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0) {
        return 0;
    }
    if (Ov002_HasAttachmentFromSlot(player, idx, self->player, self->slot) == 0) {
        return 0;
    }
    if (Ov002_CanSlotGoToGrave(player, idx) == 0) {
        return 0;
    }
    return Ov002_CountSlotsWhereExcept(self, Ov002_FitsSlotDestroyOpposingMonsterTarget,
            (u16)((unsigned char)player | ((unsigned char)idx << 8))) != 0;
}
