#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void func_ov002_0224c898(int a0, int a1, int player)
{
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].graveCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].grave;
    do {
        if (Card_GetType(slot->id) == 0x16)
            Ov002_AddToCardList(player, 14, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
}
