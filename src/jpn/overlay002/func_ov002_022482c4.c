#include "../game/ov002_duel.h"

extern u32 func_0202b824(int id);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_022482c4(int player)
{
    u32 i = 0;

    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (func_0202b824(data_ov002_022cf08c.players[player & 1].grave[i].id) == 0x17) {
            func_ov002_02253370(player, 14, i);
        }
        i++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
