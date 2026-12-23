#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224a28c(int player) {
    unsigned int i = 0;
    Ov002CardWord *row;
    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        row = data_ov002_022cf16c.players[player & 1].grave;
        do {
            if (func_0202b878(row->id) == 0xb) {
                if (func_ov002_021c33e4(player, player, i) != 0) {
                    func_ov002_02253458(player, 14, i);
                }
            }
            i++;
            row++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
