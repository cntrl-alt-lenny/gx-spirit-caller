#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b8a8(int id);
extern int func_ov002_021ca440(int arg0, int arg1);
extern int func_ov002_021b3fd8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_0224a038(int player, int unused, unsigned card) {

    unsigned target;
    int idx;
    int id;
    Ov002Player *base;
    int side = player & 1;

    Ov002CardWord *row;
    idx = 0;
    if (data_ov002_022cf16c.players[side].deckCount <= idx) return;
    {

        row = data_ov002_022cf16c.players[side].deck;
        base = &data_ov002_022cf16c.players[side];


        do {

            id = row->id;
            if (func_0202b878(id) == 10 && (target = card + 1) == func_0202b8a8(id) && func_ov002_021ca440(player, id) != 0) {
                if (func_ov002_021b3fd8(player, 11, 0x12a1, row->index * 2 + row->player) == 0) {
                    func_ov002_02253458(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
