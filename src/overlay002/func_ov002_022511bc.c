#include "game/ov002_duel.h"

extern int func_0202b950(int unused0);
extern int func_0202e234(int x);
extern int func_ov002_021ca440(int arg0, int arg1);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_022511bc(int a, int b, u32 limit) {
    int player = a & 1;
    u32 i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf16c.players[player].deckCount) {
        base = &data_ov002_022cf16c.players[(u32)player];
        p = base->deck;
        do {
            id = p->id;
            if (func_0202e234(id) != 0 && (u32)func_0202b950(id) <= limit && func_ov002_021ca440(a, id) != 0) {
                if (func_ov002_021b3fd8(a, 11, 0x12a1, p->index * 2 + p->player) == 0)
                    func_ov002_02253458(a, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
