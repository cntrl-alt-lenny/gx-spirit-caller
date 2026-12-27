#include "game/ov002_areas.h"
#include "game/ov002_duel.h"

extern int func_0202effc(int card);
extern int func_ov002_021ca440(int player, int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void func_ov002_02250670(int player, int unused1, int unused2)
{
    u32 i = 0;
    if (data_ov002_022cf16c.players[player & 1].deckCount <= i)
        return;
    do {
        int id = data_ov002_022cf16c.players[player & 1].deck[i].id;
        if (func_0202effc(id) && func_ov002_021ca440(player, id))
            Ov002_AddToCardList(player, DECK, i);
        i++;
    } while (i < data_ov002_022cf16c.players[player & 1].deckCount);
}
