#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short       : 10;
} Card021efe44;

extern int func_ov002_021c1e10(Card021efe44 *self, int player, int idx);
extern int func_ov002_021c1d64(Card021efe44 *self, int player, int idx);

int func_ov002_021efd54(Card021efe44 *self, int player, int idx)
{
    if (player != self->flag0) return 0;
    if (idx >= 5) return 0;
    {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
        if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) return 0;
    }
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    return func_ov002_021c1d64(self, player, idx) == 0;
}
