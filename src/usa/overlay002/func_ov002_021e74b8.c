#include "../game/ov002_duel.h"

struct Ov002Self;

extern unsigned int func_0202b824(int id);
extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021c1e10(struct Ov002Self *, int, int);
extern int func_ov002_021c1fa4(struct Ov002Self *, int, int, int);
int func_ov002_021e74b8(struct Ov002Self *self, int player, int idx) {
    unsigned int id;
    id = data_ov002_022cf08c.players[player & 1].slots[idx].card.id;
    if (id == 0) return 0;
    if (idx < 5) {
        if (func_ov002_021b8eec(player, idx) == 0) return 0;
    }
    if (idx == 10) return 0;
    if (func_ov002_021c1e10(self, player, idx) == 0) return 0;
    if (func_ov002_021c1fa4(self, player, idx, 1) == 0) return 0;
    if ((data_ov002_022cf08c.players[player & 1].slots[idx].flags >> 9) & 1) return 0;
    if (data_ov002_022cf08c.players[player & 1].slots[idx].active != 0) {
        return func_0202b824(id) == 0x17;
    }
    return 1;
}
