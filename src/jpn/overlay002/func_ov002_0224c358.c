#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetDefenceOrUnknown(int id);
extern int Card_IsMonster(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void func_ov002_0224c358(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].deck;
    do {
        int id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_GetDefenceOrUnknown(id) <= 0x4b0 && Card_GetType(id) == 2)
            Ov002_AddToCardList(player, DECK, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
