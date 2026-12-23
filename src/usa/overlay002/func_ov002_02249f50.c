#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern unsigned int func_0202b854(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02249f50(int player, int unused, unsigned card) {

    unsigned target;
    int idx;
    int id;
    Ov002Player *base;
    int side = player & 1;

    Ov002CardWord *row;
    idx = 0;
    if (data_ov002_022cf08c.players[side].deckCount <= idx) return;
    {

        row = data_ov002_022cf08c.players[side].deck;
        base = &data_ov002_022cf08c.players[side];


        do {

            id = row->id;
            if (func_0202b824(id) == 10 && (target = card + 1) == func_0202b854(id) && func_ov002_021ca360(player, id) != 0) {
                if (func_ov002_021b3ef8(player, 11, 0x12a1, row->index * 2 + row->player) == 0) {
                    func_ov002_02253370(player, 13, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
