#include "game/ov002_duel.h"

extern int func_0202e234(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224a4f8(int player) {
    unsigned idx = 0;
    if (data_ov002_022cf16c.players[player & 1].graveCount > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
        do {
            if (func_0202e234(row->id)) func_ov002_02253458(player, 14, idx);
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
