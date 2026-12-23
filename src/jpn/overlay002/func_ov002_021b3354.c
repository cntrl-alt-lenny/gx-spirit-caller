#include "../game/ov002_duel.h"

int func_ov002_021b3354(int a, int b, int player, int idx)
{
    u16 cur;
    cur = data_ov002_022cf08c.players[player & 1].slots[idx].chain;
    if (cur != 0) {
        do {
            Ov002Node *rec = &data_ov002_022cf08c.nodes[cur];
            int valid;
            cur = rec->next;
            valid = rec->kind >= 10;
            switch (rec->kind) {
            case 6:
            case 7:
                if ((rec->unk2 & 1) > 0)
                    valid = 1;
                break;
            }
            if (valid) {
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
