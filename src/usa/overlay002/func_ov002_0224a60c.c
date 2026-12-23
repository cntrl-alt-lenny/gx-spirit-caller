#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224a60c(int player) {
    unsigned idx = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *p = &data_ov002_022cf08c.players[player & 1];
        do {
            if (func_0202b824(row->id) == 0x16) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < p->deckCount);
    }
}
