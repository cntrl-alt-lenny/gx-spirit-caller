#include "game/ov002_duel.h"

extern int func_ov002_021ca3f0(int arg0, int arg1);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_022499b0(int player, int id)
{
    u32 i;

    if (id == 0x15b6)
        id = 0x15b7;
    i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount > i) {
        do {
            if (id == data_ov002_022cf16c.players[player & 1].deck[i].id && func_ov002_021ca3f0(player, id))
                func_ov002_02253458(player, 13, i);
            i++;
        } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
    }
}
