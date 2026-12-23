#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int idx);

void func_ov002_021b1fec(int idx, int id, int flag) {
    if (idx == 0) return;
    do {
        Ov002Node *e = &data_ov002_022cf08c.nodes[idx];
        unsigned flags4 = e->kind;
        int next = e->next;
        if (flags4 >= 6 && e->pair == id) {
            func_ov002_021b1ca4(idx);
            if (flag == 0) return;
        }
        idx = next;
    } while (idx != 0);
}
