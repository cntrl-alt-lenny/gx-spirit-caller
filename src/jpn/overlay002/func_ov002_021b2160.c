#include "../game/ov002_duel.h"
#include "ov002_core.h"

struct Ov002B2240Arg {
    char _pad[0xa];
    u16 f_a;
};

extern void func_ov002_021b1ca4(int id);

void func_ov002_021b2160(struct Ov002B2240Arg *self) {
    unsigned idx;
    Ov002Node *entry;
    unsigned next;

    idx = self->f_a;
    if (idx == 0)
        return;
    do {
        entry = &data_ov002_022cf08c.nodes[idx];
        next = entry->next;
        if (entry->kind >= 6 || entry->pair != 0x164f)
            func_ov002_021b1ca4(idx);
        idx = next;
    } while (idx != 0);
}
