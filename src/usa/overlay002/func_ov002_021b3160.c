#include "../game/ov002_duel.h"

extern int Ov002_GetSlotCardId(int, int);

int func_ov002_021b3160(int a, int b, int c, int d) {
    u16 idx = data_ov002_022cf08c.players[a & 1].slots[b].chain;
    int count = 0;
    while (idx != 0) {
        Ov002Node *n = &data_ov002_022cf08c.nodes[idx];
        int w0 = n->pair;
        u32 t = n->kind;
        idx = n->next;
        if (t >= 6 && t <= 11) {
            int x = w0 & 0xff;
            int y = ((int)(u16)w0 >> 8) & 0xff;
            int r = Ov002_GetSlotCardId(x, y);
            if (d == x) {
                u32 f = data_ov002_022cf08c.players[x & 1].slots[y].flags;
                if (((f >> 6) & 1) == 0 && r == c) {
                    count++;
                }
            }
        }
    }
    return count;
}
