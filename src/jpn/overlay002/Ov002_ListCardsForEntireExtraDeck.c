#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForEntireExtraDeck(int playerArg, int unused1, int unused2)
{
    u32 player = playerArg;
    u32 side = player & 1;
    u32 i = 0;
    if (gOv002_Duel.players[side].extraCount > i) {
        do {
            Ov002_AddToCardList(player, EXTRA_DECK, i);
            i++;
        } while (i < gOv002_Duel.players[side].extraCount);
    }
}
