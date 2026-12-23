#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202ef08(int x);
extern int func_ov002_021c33e4(int player, int other, int idx);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224f548(int player) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf16c.players[side].graveCount;
    if (i < count) {
        int id;
        Ov002CardWord *row;
        row = data_ov002_022cf16c.players[side].grave;
        do {
            id = row->id;
            if (func_0202e234(id) != 0 &&
                func_0202ef08(id) != 0 &&
                func_ov002_021c33e4(player, player, i) != 0) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[side].graveCount);
    }
}
