#include "../game/ov002_duel.h"

extern int func_0202e1e0(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224a410(int player) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (func_0202e1e0(row->id)) func_ov002_02253370(player, 14, idx);
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
