/* func_ov002_021c2e44: count the copies of a card in a player's graveyard. */
#include "../game/ov002_duel.h"

int func_ov002_021c2e44(int side, u32 id)
{
    int result = 0;
    u32 i;
    for (i = 0; i < data_ov002_022cf08c.players[side & 1].graveCount; i++) {
        if (data_ov002_022cf08c.players[side & 1].grave[i].id == id) result++;
    }
    return result;
}
