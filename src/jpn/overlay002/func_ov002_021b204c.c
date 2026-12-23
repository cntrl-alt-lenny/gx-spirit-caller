#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int idx, int val, Ov002Node *e);

void func_ov002_021b204c(int idx, int val, int flag) {
    while (idx != 0) {
        Ov002Node *e = &data_ov002_022cf08c.nodes[idx];
        int next = e->next;
        if (e->kind < 6 && e->pair == val) {
            func_ov002_021b1ca4(idx, e->pair, e);
            if (!flag) return;
        }
        idx = next;
    }
}
