#include "game/ov002_duel.h"

extern int func_0202e234(int x);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02249268(int player) {
    int j;
    int i;
    int side;
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; j < data_ov002_022cf16c.players[side & 1].graveCount; j++) {
            if (func_0202e234(data_ov002_022cf16c.players[side & 1].grave[j].id)
                && func_ov002_021c33e4(player, side, j)) {
                func_ov002_02253458(side, 0xe, j);
            }
        }
    }
}
