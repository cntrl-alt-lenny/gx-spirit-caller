#include "game/ov002_areas.h"

/* Ov002_ListCardsForTributeDoll: adds this hand card to the card list if it has level 7 and can be
 * Special Summoned. */
#include "../game/ov002_duel.h"

extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForTributeDoll(int player, int unused, int index) {
    Ov002CardWord *card = &gOv002_Duel.players[player & 1].hand[index];
    int id = card->id;

    if (Ov002_GetHandCardLevel(player, card->index * 2 + card->player) != 7) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, HAND, index);
}
