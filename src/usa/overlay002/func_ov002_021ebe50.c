#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);

int func_ov002_021ebe50(Card021c1e44 *a0, int a1, int a2) {
    if (a2 >= 5) return 0;
    if (a1 == a0->flag0) return 0;
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[a1 & 1].slots[a2].active == 0) return 0;
    return func_ov002_021c1d64(a0, a1, a2) == 0;
}
