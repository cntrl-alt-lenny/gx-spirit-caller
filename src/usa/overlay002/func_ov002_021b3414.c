#include "../game/ov002_duel.h"
#include "ov002_core.h"

int func_ov002_021b3414(int row_sel, int col_idx, int lo_want, int hi_want)
{
    Ov002CardWord *slot;
    unsigned int field;
    u16 idx;
    Ov002Slot *row;

    row = data_ov002_022cf08c.players[row_sel & 1].slots;
    slot = &row[col_idx].card;
    if (slot->id == 0)
        return 0;

    idx = data_ov002_022cf08c.players[row_sel & 1].slots[col_idx].chain;
    if (idx == 0)
        goto not_found;

    do {
        Ov002Node *rec = &data_ov002_022cf08c.nodes[idx];
        u16 next;

        field = rec->kind;
        next = rec->next;
        if (field >= 6) {
            u16 f0 = rec->pair;
            u8 lo_byte = f0;
            u8 hi_byte = f0 >> 8;
            if (lo_byte == lo_want && hi_byte == hi_want)
                return field;
        }
        idx = next;
    } while (idx != 0);

not_found:
    return 0;
}
