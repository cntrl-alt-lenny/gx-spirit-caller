#include "../game/ov002_duel.h"
#include "ov002_core.h"

int func_ov002_021b3234(int player, int idx)
{
    int count;
    u16 cur;

    count = 0;
    cur = data_ov002_022cf08c.players[player & 1].slots[idx].chain;
    if (cur == 0)
        return count;

    do {
        Ov002Node *rec = &data_ov002_022cf08c.nodes[cur];
        u16 next = rec->next;

        if (rec->kind >= 10) {
            u16 f0 = rec->pair;
            u8 side = f0;
            u8 slot = f0 >> 8;
            Ov002CardWord *s = &data_ov002_022cf08c.players[side & 1].slots[slot].card;
            if (s->id != 0)
                count++;
        }
        cur = next;
    } while (cur != 0);
    return count;
}
