#include "../game/ov002_duel.h"

extern unsigned int Card_GetIcon(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224c078(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].deck;
    do {
        if (Card_GetIcon(slot->id) == 2)
            Ov002_AddToCardList(player, 13, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
