#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202de9c(int unused0);
extern int func_0202eac8(int id);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02251908(int a) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < data_ov002_022cf16c.players[player].deckCount) {
        base = &data_ov002_022cf16c.players[(u32)player];
        p = base->deck;
        do {
            u32 id = p->id;
            if (func_0202e234(id) != 0 && func_0202de9c(id) == 0 && func_0202eac8(id) != 0 && func_ov002_021ca440(a, id) != 0)
                func_ov002_02253458(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
