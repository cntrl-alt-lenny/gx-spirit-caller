#include "game/ov002_duel.h"

extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224f3e4(int player, int unused, int category) {
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf16c.players[side].graveCount;
    if (i < count) {
        Ov002CardWord *row;
        row = data_ov002_022cf16c.players[side].grave;
        do {
            if ((row->id == 0xfbe || row->id == 0x18c5) &&
                category != row->index * 2 + row->player) {
                func_ov002_02253458(player, 14, i);
            }
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[side].graveCount);
    }
}
