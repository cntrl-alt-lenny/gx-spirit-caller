#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_0202ef38(int a0);
extern unsigned int func_0202b8a8(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02250540(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf16c.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[b0].deck;
        Ov002Player *base = &data_ov002_022cf16c.players[b0];
        do {
            int id = row->id;
            if (func_0202e234(id) != 0 && func_0202ef38(id) != 0 && (int)func_0202b8a8(id) <= 4) {
                func_ov002_02253458(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
