#include "../game/ov002_duel.h"

extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021bcf50(int self);
extern int func_ov002_021c1874(int self, int arg1);

/* Callers pass a card id as the third argument; it is not used here. */
int func_ov002_021c194c(int self, int idx, int id) {
    if (data_ov002_022cf08c.players[self & 1].slots[idx].card.id == 0) return 0;
    if (data_ov002_022cf08c.players[self & 1].slots[idx].active == 0) return 1;
    if (func_ov002_021c1874(self, idx) != 0) return 0;
    if (func_ov002_021b8eec(self, idx) != 0) {
        if (func_ov002_021bcf50(1 - self) < 0) return 0;
    }
    return 1;
}
