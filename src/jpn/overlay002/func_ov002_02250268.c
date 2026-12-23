#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02250268(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        do {
            if (func_0202b824(data_ov002_022cf08c.players[player & 1].grave[i].id) == 0xf)
                func_ov002_02253370(player, 14, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
    }
}
