#include "game/ov002_duel.h"

extern unsigned int func_0202b890(int id);
extern int func_0202e234(int x);
extern int func_ov002_021b9128(int a, int b);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224aa14(int player, int card) {
    int idx = 0;
    Ov002CardWord *row;
    Ov002Player *base;
    int side = player & 1;
    if (data_ov002_022cf16c.players[side].graveCount <= idx) return;
    {
        base = &data_ov002_022cf16c.players[side];
        row = data_ov002_022cf16c.players[side].grave;
        do {
            unsigned int id = row->id;
            unsigned int attr;
            if (func_0202e234(id) != 0) {
                attr = func_0202b890(card);
                if (func_ov002_021b9128(id, attr) != 0) {
                func_ov002_02253458(player, 14, idx);
            }
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
