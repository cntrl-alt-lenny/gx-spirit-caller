#include "game/ov002_duel.h"

extern unsigned int func_0202b890(int id);
extern int func_0202b950(int unused0);
extern int func_0202e234(int x);
extern int func_ov002_021ca440(int arg0, int arg1);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02249818(int player, int card) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (data_ov002_022cf16c.players[player & 1].deckCount > i) {
        base = &data_ov002_022cf16c.players[player & 1];
        p = base->deck;
        do {
            id = p->id;
            if (func_0202e234(id) != 0 &&
                func_0202b950(id) <= 0x5dc &&
                func_0202b890(id) == func_0202b890(card) &&
                func_ov002_021ca440(player, id) != 0 &&
                func_ov002_021b3fd8(player, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                func_ov002_02253458(player, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
