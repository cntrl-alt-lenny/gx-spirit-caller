#include "../game/ov002_duel.h"

extern void func_ov002_021b1ca4(int id);

void func_ov002_021b26c4(int idx)
{
    int id = data_ov002_022cf08c.records[idx].unk2;
    int next;
    if (id == 0) {
        return;
    }
    do {
        Ov002Node *n = &data_ov002_022cf08c.nodes[id];
        next = n->next;
        if (n->kind == 3) {
            func_ov002_021b1ca4(id);
        }
        id = next;
    } while (next != 0);
}
