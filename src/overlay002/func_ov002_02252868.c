#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8a8(int id);
extern int func_ov002_021ca440(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02252868(int player) {
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = data_ov002_022cf16c.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = data_ov002_022cf16c.players[side].deck;
        Ov002Player *base = &data_ov002_022cf16c.players[side];
        do {
            int id = row->id;
            if (func_0202b878(id) == 9) {
                if ((int)func_0202b8a8(id) <= 4) {
                    if (func_ov002_021ca440(player, id) != 0) {
                        func_ov002_02253458(player, 13, idx);
                    }
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
