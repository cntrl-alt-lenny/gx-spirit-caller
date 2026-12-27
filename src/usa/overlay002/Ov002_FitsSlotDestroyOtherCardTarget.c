#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short kind:5;
    unsigned short rest:10;
    unsigned short :6;
    unsigned short identity:9;
    unsigned short :1;
} Card;
typedef struct {
    unsigned short f0;
    unsigned short flag0:1;
    unsigned short field:5;
    unsigned short :10;
} Card021c1e44;

extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
int Ov002_FitsSlotDestroyOtherCardTarget(Card *self, int player, int idx) {
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player == self->identity) return 0;
    if (func_ov002_021c1d64((Card021c1e44 *)self, player, idx) != 0) return 0;
    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
