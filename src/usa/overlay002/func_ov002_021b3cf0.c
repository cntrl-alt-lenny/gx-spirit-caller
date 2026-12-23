#include "../game/ov002_duel.h"

int func_ov002_021b3cf0(u32 idx, u16 x, u16 y) {
    int count = 0;
    Ov002Node *e;

    if (idx != 0) {
        do {
            e = &data_ov002_022cf08c.nodes[idx];
            idx = e->next;
            if (e->kind < 6) {
                if (e->pair == x && e->value == y) {
                    count++;
                }
            }
        } while (idx != 0);
    }
    return count;
}
