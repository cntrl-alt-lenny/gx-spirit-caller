#include "game/ov002_duel.h"

extern void func_ov002_021b1d84(int idx);

void func_ov002_021b218c(int idx, int arg1, int arg2, int arg3)
{
    Ov002Node *node;
    int next;

    if (idx == 0)
        return;
    do {
        node = &data_ov002_022cf16c.nodes[idx];
        next = node->next;
        if (node->kind == arg2 && node->pair == arg1) {
            func_ov002_021b1d84(idx);
            if (arg3 == 0)
                return;
        }
        idx = next;
    } while (next != 0);
}
