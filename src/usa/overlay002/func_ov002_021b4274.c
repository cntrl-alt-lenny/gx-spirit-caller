/* func_ov002_021b4274: walk the index-linked list rooted at self->head
 * (0 terminates) through the shared 8-byte-stride node table
 * data_ov002_022cf08c.nodes, calling the callback on each node until it returns
 * non-zero; return that node, or 0 if the list is exhausted. */
#include "../game/ov002_duel.h"

struct S021b4354 { char _pad[10]; unsigned short head; };

void *func_ov002_021b4274(struct S021b4354 *self, int (*cb)(Ov002Node *, void *), void *extra) {
    unsigned short idx = self->head;
    Ov002Node *node;
    if (idx == 0) goto ret0;
    do {
        node = &data_ov002_022cf08c.nodes[idx];
        idx = node->next;
        if (cb(node, extra)) return node;
    } while (idx != 0);
ret0:
    return 0;
}
