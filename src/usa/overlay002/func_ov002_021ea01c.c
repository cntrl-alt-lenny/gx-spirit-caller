#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side:1;
    unsigned short rest:15;
} Card;

extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
int func_ov002_021ea01c(Card *card, int side, int slot) {
    if (slot < 5) {
        if (func_ov002_021b8eec(side, slot) == 0) return 0;
    }
    if (data_ov002_022cf08c.players[side & 1].slots[slot].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[slot].active != 0) return 0;
    return func_ov002_021c1e10(card, side, slot) != 0;
}
