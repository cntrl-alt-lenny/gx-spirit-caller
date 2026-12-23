#include "../game/ov002_duel.h"

extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_022498c8(int player, int id)
{
    u32 i;

    if (id == 0x15b6)
        id = 0x15b7;
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        do {
            if (id == data_ov002_022cf08c.players[player & 1].deck[i].id && func_ov002_021ca310(player, id))
                func_ov002_02253370(player, 13, i);
            i++;
        } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
    }
}
