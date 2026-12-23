#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224a6f4(int player) {
    unsigned idx = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].deck;
        Ov002Player *p = &data_ov002_022cf16c.players[player & 1];
        do {
            if (func_0202b878(row->id) == 0x16) {
                func_ov002_02253458(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < p->deckCount);
    }
}
