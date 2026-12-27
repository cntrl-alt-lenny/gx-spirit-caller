#include "../game/ov002_duel.h"

typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
    unsigned short rest : 15;
} Hdr;

extern int func_ov002_021c1e10(Hdr *card, int side, int slot);
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021c1fa4(void *card, int side, int slot, int check);

int Ov002_FitsSlotDestroyOpposingAttackTarget(Hdr *self, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (player == self->side)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].value != 0)
        return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;
    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
