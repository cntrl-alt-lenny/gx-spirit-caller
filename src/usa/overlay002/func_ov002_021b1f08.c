/* func_ov002_021b1f08: allocate a new node index for a0 via
 * func_ov002_021b1c68, append it to the tail of the singly-linked list
 * rooted at records[a0].unk2 (chained through the u16 "next" field of
 * each 8-byte node), then
 * initialize the new nodes entry: kind/unk2 nibbles packed
 * from a1, pair=a2, value=a3, next=0.
 */
#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int func_ov002_021b1c68(int a0);

void func_ov002_021b1f08(int a0, int a1, int a2, int a3) {
    int newIdx;
    u16 head;
    u16 idx;
    u16 *p;
    unsigned char lo;
    unsigned char hi;
    Ov002Node *e;

    newIdx = func_ov002_021b1c68(a0);
    head = data_ov002_022cf08c.records[a0].unk2;
    p = &data_ov002_022cf08c.records[a0].unk2;
    e = &data_ov002_022cf08c.nodes[newIdx];

    if (head == 0) goto write;

    idx = head;
    do {
        p = &data_ov002_022cf08c.nodes[idx].next;
        idx = *p;
    } while (idx != 0);

write:
    *p = (u16)newIdx;

    lo = a1 & 0xf;
    hi = (a1 & 0xf0) >> 4;
    e->kind = lo;
    e->unk2 = hi;
    e->pair = a2;
    e->value = a3;
    e->next = 0;
}
