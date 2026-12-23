#include "game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; unsigned short rest:15; } Card;
typedef struct { unsigned short f0; unsigned short flag0:1; unsigned short field:5; unsigned short :10; } Card021c1e44;

extern int func_ov002_021c1ef0(Card *card, int side, int slot);
extern int func_ov002_021c1e44(Card021c1e44 *a0, int a1, int a2);
int func_ov002_021e97bc(void *self, int player, int idx) {
    if (idx >= 5) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf16c.players[player & 1].slots[idx].active == 0) return 0;
    if (func_ov002_021c1ef0(self, player, idx) == 0) return 0;
    return func_ov002_021c1e44(self, player, idx) == 0;
}
