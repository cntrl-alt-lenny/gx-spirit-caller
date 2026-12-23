#include "../game/ov002_duel.h"

extern int func_0202e1e0(int x);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02249180(int player) {
    int j;
    int i;
    int side;
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < data_ov002_022cf08c.players[side & 1].graveCount; j++) {
            if (func_0202e1e0(data_ov002_022cf08c.players[side & 1].grave[j].id)
                && func_ov002_021c3304(player, side, j)) {
                func_ov002_02253370(side, 0xe, j);
            }
        }
    }
}
