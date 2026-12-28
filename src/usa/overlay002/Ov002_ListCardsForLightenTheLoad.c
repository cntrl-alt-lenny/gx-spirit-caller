#include "game/ov002_areas.h"

/* Ov002_ListCardsForLightenTheLoad: adds this hand card to the card list if it has level 7 or higher. */
#include "../game/ov002_duel.h"

extern int Ov002_GetHandCardLevel(int side, int copy);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForLightenTheLoad(int player, int unused, int index) {
    Ov002CardWord *card = &gOv002_Duel.players[player & 1].hand[index];

    if (Ov002_GetHandCardLevel(player, card->index * 2 + card->player) < 7) return;
    Ov002_AddToCardList(player, HAND, index);
}
