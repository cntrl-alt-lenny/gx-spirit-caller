#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int Card_IsArchfiend(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForArchfiendsRoar(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].grave;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_IsArchfiend(id) != 0 && func_ov002_021c3304(player, player, i) != 0)
            Ov002_AddToCardList(player, GRAVE, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
