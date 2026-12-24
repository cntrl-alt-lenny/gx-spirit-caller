#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int a, int b);

u16 func_ov002_021b3694(int arg0, int arg1, int arg2, int arg3) {
    int player = arg0 & 1;
    u16 v = data_ov002_022cf08c.players[player].slots[arg1].chain;
    if (v != 0) {
        do {
            Ov002Node *e = &data_ov002_022cf08c.nodes[v];
            u16 next = e->next;
            if (e->kind >= 6) {
                int val = e->pair;
                int lo, hi;
                hi = (val >> 8) & 0xff;
                lo = val & 0xff;
                if (arg2 == Ov002_GetSlotCardId(lo, hi)) {
                    if (arg3 != 0) {
                    u32 fl = data_ov002_022cf08c.players[lo & 1].slots[hi].flags;
                    u32 h = data_ov002_022cf08c.players[lo & 1].slots[hi].active;
                    if (!((h & ~((fl >> 6) & 1)) & ~(((fl >> 1) | (fl >> 2)) & 1))) {
                        v = next;
                        continue;
                    }
                    }
                    return val;
                }
            }
            v = next;
        } while (v != 0);
    }
    return 0xffff;
}
