#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224a498(int player, int card) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].grave;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (func_0202b824(row->id) == func_0202b824(card)) func_ov002_02253370(player, 14, idx);
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
