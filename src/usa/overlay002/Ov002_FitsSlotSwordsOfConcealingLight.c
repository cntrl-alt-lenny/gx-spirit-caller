#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);

int Ov002_FitsSlotSwordsOfConcealingLight(Card021c1e44 *self, int player, int idx) {
    unsigned int id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (idx >= 5) return 0;
    if (player != 1 - self->flag0) return 0;
    if (id == 0) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active == 0) {
        if (data_ov002_022cf08c.players[player & 1].slots[idx].value != 0) return 0;
    }
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    else return 1;
}
