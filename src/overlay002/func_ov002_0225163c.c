#include "game/ov002_duel.h"

extern u32 func_ov002_021b947c(int card);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0225163c(int a, int b, int c) {
    u16 n = data_ov002_022cf16c.players[a & 1].slots[c].chain;
    while (n != 0) {
        Ov002Node *p = &data_ov002_022cf16c.nodes[n];
        n = p->next;
        if (p->kind < 6 && p->pair == b) {
            u32 v = func_ov002_021b947c(p->value);
            if ((u8)((u16)v >> 8) == 14) {
                u8 player = v;
                u16 idx = v >> 16;
                if (func_ov002_021c33e4(a, player, idx) != 0)
                    func_ov002_02253458(player, 14, idx);
            }
        }
    }
}
