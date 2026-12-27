#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(u32 player, u32 area, u32 sourceIndex);

void Ov002_ListCardsForEntireExtraDeck(int playerArg, int unused1, int unused2)
{
    u32 player = playerArg;
    u32 side = player & 1;
    u32 i = 0;
    if (data_ov002_022cf08c.players[side].extraCount > i) {
        do {
            Ov002_AddToCardList(player, EXTRA_DECK, i);
            i++;
        } while (i < data_ov002_022cf08c.players[side].extraCount);
    }
}
