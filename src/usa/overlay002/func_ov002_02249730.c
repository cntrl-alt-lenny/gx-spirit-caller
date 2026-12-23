#include "../game/ov002_duel.h"

extern unsigned int func_0202b83c(int id);
extern int func_0202b8fc(int unused0);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02249730(int player, int card) {
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        base = &data_ov002_022cf08c.players[player & 1];
        p = base->deck;
        do {
            id = p->id;
            if (func_0202e1e0(id) != 0 &&
                func_0202b8fc(id) <= 0x5dc &&
                func_0202b83c(id) == func_0202b83c(card) &&
                func_ov002_021ca360(player, id) != 0 &&
                func_ov002_021b3ef8(player, 11, 0x12a1, p->index * 2 + p->player) == 0) {
                func_ov002_02253370(player, 13, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
