#include "../game/ov002_duel.h"

typedef struct {
    unsigned short a;
    unsigned short side : 1;
} Card;

extern void func_ov002_0228090c(int side, int *out1, int *out2, int flag);
extern void Ov002_ComputeCardStats(int side, int index, int *out);
int Ov002_AiUsesWindstormOfEtaqua(Card *card) {
    int out[11];
    int limit;
    int unused;
    int i;
    func_ov002_0228090c(card->side, &limit, &unused, 1);
    for (i = 0; i <= 4; i++) {
        int side = 1 - card->side;
        if (data_ov002_022cf08c.players[side & 1].slots[i].card.id != 0 && data_ov002_022cf08c.players[side & 1].slots[i].active != 0) {
            Ov002_ComputeCardStats(side, i, out);
            if (data_ov002_022cf08c.players[(1 - card->side) & 1].slots[i].value != 0) {
                if (out[6] > limit && out[5] < limit) return 1;
            } else {
                if (out[5] > limit && out[6] < limit) return 1;
            }
        }
    }
    return 0;
}
