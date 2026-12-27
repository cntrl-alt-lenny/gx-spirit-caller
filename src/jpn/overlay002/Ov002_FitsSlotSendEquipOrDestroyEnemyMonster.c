#include "../game/ov002_duel.h"

struct Ov002Self {
    u16 f0;
    u16 b0:1;
    u16 idx:5;
    u16 rest:10;
    char pad4[6];
    u16 f_a;
};

extern int Ov002_FitsSlotDestroyOpposingMonsterTarget(struct Ov002Self *effect, int player,
        int slot);
extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);
extern int func_ov002_021c22cc(int player, int index);
typedef int (*Callback02257888)(void *self, int player, int idx);
extern int Ov002_CountSlotsWhereExcept(void *effect, Callback02257888 test, int exceptLocation);
int Ov002_FitsSlotSendEquipOrDestroyEnemyMonster(struct Ov002Self *self, int player, int idx)
{
    if (self->f_a != 0)
        return Ov002_FitsSlotDestroyOpposingMonsterTarget(self, player, idx);
    if (player != self->b0) return 0;
    if (idx < 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (Ov002_HasAttachmentFromSlot(player, idx, self->b0, self->idx) == 0) return 0;
    if (func_ov002_021c22cc(player, idx) == 0) return 0;
    return Ov002_CountSlotsWhereExcept(self, (Callback02257888)Ov002_FitsSlotDestroyOpposingMonsterTarget, (u16)((unsigned char)player | ((unsigned char)idx << 8))) != 0;
}
