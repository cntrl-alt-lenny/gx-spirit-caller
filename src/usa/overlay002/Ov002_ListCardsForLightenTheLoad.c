#include "game/ov002_areas.h"

/* Ov002_ListCardsForLightenTheLoad: if this hand card has level 7 or higher (func_ov002_021c37e4), start action
 * 11 on it. */
#include "../game/ov002_duel.h"

extern int func_ov002_021c37e4(int side, int copy);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForLightenTheLoad(int player, int unused, int index) {
    Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].hand[index];

    if (func_ov002_021c37e4(player, card->index * 2 + card->player) < 7) return;
    Ov002_AddToCardList(player, HAND, index);
}
