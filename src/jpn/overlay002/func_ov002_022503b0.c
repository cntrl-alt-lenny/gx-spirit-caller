#include "../game/ov002_duel.h"

extern int func_0202df24(int a, int b);
extern int func_ov002_021c3304(int a, int b, int c);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_022503b0(int player, int unused, int code) {
    unsigned int i = 0;
    Ov002CardWord *e;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        e = data_ov002_022cf08c.players[player & 1].grave;
        do {
            if (func_0202df24(e->id, code) != 0 && func_ov002_021c3304(player, player, i) != 0)
                func_ov002_02253370(player, 14, i);
            i++;
            e++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
