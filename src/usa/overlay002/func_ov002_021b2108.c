/* func_ov002_021b2108: linked-list scan + conditional callback. */
#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int idx);

void func_ov002_021b2108(int idx, int arg1, int arg2, int arg3)
{
    Ov002Node *node;
    int next;

    if (idx == 0)
        return;
    do {
        node = &data_ov002_022cf08c.nodes[idx];
        next = node->next;
        if (node->value == arg2 && node->pair == arg1) {
            func_ov002_021b1ca4(idx);
            if (arg3 == 0)
                return;
        }
        idx = next;
    } while (next != 0);
}
