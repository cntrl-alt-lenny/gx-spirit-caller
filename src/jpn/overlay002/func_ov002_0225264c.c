#include "../game/ov002_duel.h"

extern int func_0202f524(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0225264c(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf08c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[side];
        do {
            if (func_0202f524(row->id)) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
