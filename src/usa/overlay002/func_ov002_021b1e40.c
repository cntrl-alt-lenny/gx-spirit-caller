#include "../game/ov002_duel.h"
#include "ov002_core.h"

extern int func_ov002_021b1c68(int a0);

void func_ov002_021b1e40(int a0, int a1, int a2, int a3, int a4) {
    int newIdx;
    u16 *p;
    u16 idx;
    unsigned char lo;
    unsigned char hi;
    Ov002Node *e;
    Ov002Player *base;

    newIdx = func_ov002_021b1c68(a0);
    base = &data_ov002_022cf08c.players[a0 & 1];
    e = &data_ov002_022cf08c.nodes[newIdx];
    p = &base->slots[a1].chain;

    idx = *p;
    while (idx != 0) {
        p = &data_ov002_022cf08c.nodes[idx].next;
        idx = *p;
    }

    *p = (u16)newIdx;

    lo = a2 & 0xf;
    hi = (a2 & 0xf0) >> 4;
    e->kind = lo;
    e->unk2 = hi;
    e->pair = a3;
    e->value = a4;
    e->next = 0;
}
