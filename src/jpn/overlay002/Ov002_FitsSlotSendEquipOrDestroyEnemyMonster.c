#include "../game/ov002_chain.h"

extern int Ov002_FitsSlotDestroyOpposingMonsterTarget(Ov002Effect *effect, int player, int slot);
extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
extern int Ov002_CanSlotGoToGrave(int player, int index);
extern int Ov002_CountSlotsWhereExcept(void *effect, Ov002SlotTest test, int exceptLocation);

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
