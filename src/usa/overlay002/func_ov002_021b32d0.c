#include "../game/ov002_duel.h"

int func_ov002_021b32d0(int a, int b, int player, int idx)
{
    u16 cur;
    cur = data_ov002_022cf08c.players[player & 1].slots[idx].chain;
    if (cur != 0) {
        do {
            Ov002Node *rec = &data_ov002_022cf08c.nodes[cur];
            cur = rec->next;
            if (rec->kind >= 10) {
                int f0 = rec->pair;
                u8 side = f0;
                u8 slot = f0 >> 8;
                if (side == a && slot == b)
                    return 1;
            }
        } while (cur != 0);
    }
    return 0;
}
