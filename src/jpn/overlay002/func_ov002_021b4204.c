#include "../game/ov002_duel.h"

Ov002Node *func_ov002_021b4204(u32 a, u32 b, int (*cb)(Ov002Node *, u32), u32 arg) {
    u16 idx = data_ov002_022cf08c.players[a & 1].slots[b].chain;
    Ov002Node *n;
    while (idx != 0) {
        n = &data_ov002_022cf08c.nodes[idx];
        idx = n->next;
        if (cb(n, arg) != 0) {
            return n;
        }
    }
    return 0;
}
