/* func_ov002_021aea7c: make a new copy of a card for a player and record which card it is. */
#include "../game/ov002_duel.h"

Ov002CardWord func_ov002_021aea7c(int player, int id)
{
    union { Ov002CardWord card; int raw; } v = {0};
    int index = data_ov002_022cf08c.players[player & 1].nextIndex++;
    v.card.player = player;
    v.card.id = id;
    v.card.index = index;
    data_ov002_022cf08c.records[v.card.index * 2 + v.card.player].id = id;
    return v.card;
}
