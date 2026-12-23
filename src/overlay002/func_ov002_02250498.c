#include "game/ov002_duel.h"

extern int func_0202df78(int a, int b);
extern int func_ov002_021c33e4(int a, int b, int c);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_02250498(int player, int unused, int code) {
    unsigned int i = 0;
    Ov002CardWord *e;
    if (data_ov002_022cf16c.players[player & 1].graveCount > i) {
        e = data_ov002_022cf16c.players[player & 1].grave;
        do {
            if (func_0202df78(e->id, code) != 0 && func_ov002_021c33e4(player, player, i) != 0)
                func_ov002_02253458(player, 14, i);
            i++;
            e++;
        } while (i < data_ov002_022cf16c.players[player & 1].graveCount);
    }
}
