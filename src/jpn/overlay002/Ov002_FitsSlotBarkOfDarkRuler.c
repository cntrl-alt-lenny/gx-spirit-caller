#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;

extern int gOv002_Battle[];
extern int func_ov002_021c1e10(Card021c1e44 *card, int side, int slot);
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);
int Ov002_FitsSlotBarkOfDarkRuler(Card021c1e44 *self, int player, int idx) {
    int info[11];
    int value;
    if (idx >= 5) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].card.id == 0) return 0;
    if (player == self->flag0) return 0;
    if (!((gOv002_Battle[0] == player && gOv002_Battle[7] == idx) ||
          (gOv002_Battle[1] == player && gOv002_Battle[8] == idx))) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0) return 0;
    Ov002_ComputeCardStats(player, idx, info);
    value = info[5] > info[6] ? info[5] : info[6];
    if (value / 100 == 0) return 0;
    return 1;
}
