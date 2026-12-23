#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224d794(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf16c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf16c.players[side];
        do {
            if (func_0202b878(row->id) == 10) {
                func_ov002_02253458(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
