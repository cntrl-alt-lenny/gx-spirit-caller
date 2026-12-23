/* func_ov002_021b3b30: search the node chain (start id in idx) for the
 * first node with kind(:4 at +2) < 6 AND pair(+0) == key; return that node
 * pointer, else 0. next(+6) is loaded early and doubles as the loop index. */
#include "../game/ov002_duel.h"

void *func_ov002_021b3b30(int idx, int key)
{
    Ov002Node *p;

    while (idx != 0) {
        p = &data_ov002_022cf08c.nodes[idx];
        idx = p->next;
        if (p->kind < 6 && p->pair == key) {
            return p;
        }
    }
    return 0;
}
