#include "../game/ov002_duel.h"

extern int func_ov002_021c1fa4(void *card, int side, int slot, int check);
extern int Ov002_GetSlotAttack(int player, int idx);

typedef struct {
    unsigned short pad0;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short pad2[4];
    unsigned short limit;
} Obj;

int Ov002_FitsSlotDestroyOpposingUpToAttack(Obj *self, int player, int idx) {
    if (idx >= 5)
        return 0;
    if (player == self->side)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0)
        return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0)
        return 0;
    return Ov002_GetSlotAttack(player, idx) <= self->limit;
}
