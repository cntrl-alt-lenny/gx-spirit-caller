#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef Card Card021c1e44;

extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
int Ov002_FitsSlotStopDefense(Card *self, int player, int idx) {
    if (idx >= 5) return 0;
    if (player == self->side) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    return data_ov002_022cf08c.players[player & 1].slots[idx].value != 0;
}
