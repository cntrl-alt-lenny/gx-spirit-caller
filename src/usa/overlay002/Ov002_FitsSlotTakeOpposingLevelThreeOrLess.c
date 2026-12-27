#include "../game/ov002_duel.h"

struct Ov002Self {
    u16 f0;
    u16 b0 : 1;
};

extern int Ov002_CanChangeControl(int self, int idx, int id);
extern int func_ov002_021c1d64(struct Ov002Self *self, int player, int idx);
extern int Ov002_GetSlotLevel(int player, int slot);

int Ov002_FitsSlotTakeOpposingLevelThreeOrLess(struct Ov002Self *self, int player, int idx) {
    Ov002CardWord *slot;

    if (idx >= 5) {
        return 0;
    }

    slot = &data_ov002_022cf08c.players[player & 1].slots[idx].card;
    if (slot->id == 0) {
        return 0;
    }
    if (player == self->b0) {
        return 0;
    }
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) {
        return 0;
    }
    if (Ov002_CanChangeControl(player, idx, self->f0) == 0) {
        return 0;
    }
    if (func_ov002_021c1d64(self, player, idx) != 0) {
        return 0;
    }
    return Ov002_GetSlotLevel(player, idx) <= 3;
}
