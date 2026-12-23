#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern unsigned int func_0202b8a8(int id);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224f9c0(int player) {
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf16c.players[player & 1].deckCount;
    if (i < count) {
        Ov002CardWord *row = data_ov002_022cf16c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf16c.players[player & 1];
        do {
            int id = row->id;
            if (func_0202e234(id) != 0) {
                if (func_0202b8a8(id) == 4) {
                    if (func_ov002_021ca440(player, id) != 0) {
                        func_ov002_02253458(player, 13, i);
                    }
                }
            }
            i++;
            row++;
        } while (i < base->deckCount);
    }
}
