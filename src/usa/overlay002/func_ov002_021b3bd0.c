/* func_ov002_021b3bd0: walk the linked list in the duel's nodes (stride 8,
 * next index at +6) starting at idx, looking for the first entry whose
 * kind (low nibble at +2) is 1 or 2, pair(+0)==id, unk2 (bits[7:4] of
 * +2)==0, and (val<0 || value==val). Returns that entry pointer, else 0. */
#include "../game/ov002_duel.h"

void *func_ov002_021b3bd0(int idx, int id, int val) {
    while (idx != 0) {
        Ov002Node *e = &data_ov002_022cf08c.nodes[idx];
        int next = e->next;
        if (e->kind != 1 && e->kind != 2)
            goto fail;
        if (e->pair != id)
            goto fail;
        if (e->unk2 != 0)
            goto fail;
        if (val >= 0 && val != e->value)
            goto fail;
        return e;
    fail:
        idx = next;
    }
    return 0;
}
