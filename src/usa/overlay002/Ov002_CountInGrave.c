/* Ov002_CountInGrave: count the copies of a card in a player's graveyard. */
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"

int Ov002_CountInGrave(int side, u32 id)
{
    int result = 0;
    u32 i;
    for (i = 0; i < gOv002_Duel.players[side & 1].graveCount; i++) {
        if (gOv002_Duel.players[side & 1].grave[i].id == id) result++;
    }
    return result;
}
