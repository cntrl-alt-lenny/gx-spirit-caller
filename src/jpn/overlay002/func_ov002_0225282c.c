#include "../game/ov002_duel.h"

extern int func_0202f418(int x);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0225282c(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            if (func_0202f418(row->id) != 0) {
                func_ov002_02253370(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
