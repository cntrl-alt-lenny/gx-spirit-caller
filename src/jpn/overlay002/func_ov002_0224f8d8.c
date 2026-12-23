#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224f8d8(int player) {
    unsigned int i = 0;
    unsigned int count = data_ov002_022cf08c.players[player & 1].deckCount;
    if (i < count) {
        Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            int id = row->id;
            if (func_0202e1e0(id) != 0) {
                if (func_0202b854(id) == 4) {
                    if (func_ov002_021ca360(player, id) != 0) {
                        func_ov002_02253370(player, 13, i);
                    }
                }
            }
            i++;
            row++;
        } while (i < base->deckCount);
    }
}
