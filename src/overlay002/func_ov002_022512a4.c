#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_0202b950(int unused0);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_022512a4(int a, int b) {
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
            if (func_0202b878(id) == func_0202b878(b) && func_0202b950(id) <= 0x5dc) {
                if (func_ov002_021b3fd8(a, 11, 0x12a1, p->index * 2 + p->player) == 0)
                    func_ov002_02253458(a, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
