#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short kind:5; unsigned short rest:10; unsigned short pad:6; unsigned short tag:9; unsigned short rest2:1; } Card;

extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
int Ov002_FitsSlotDestroyOtherFaceUpLowAtk(Card *self, int player, int idx) {
    if (idx > 4) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == self->tag) return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    return Ov002_GetSlotAttack(player, idx) <= 1000;
}
