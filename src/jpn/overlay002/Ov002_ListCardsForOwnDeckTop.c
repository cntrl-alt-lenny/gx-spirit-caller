#include "game/ov002_areas.h"

/* Ov002_ListCardsForOwnDeckTop: if player's cf09c list is non-empty, post a kind-13
 * entry to the Ov002_AddToCardList list sink. */
#include "ov002_core.h"
void Ov002_ListCardsForOwnDeckTop(int player, int unused1, int unused2) {
    if (*(int *)((char *)gOv002_Duel_DeckCount + (player & 1) * 0x868) == 0)
        return;
    Ov002_AddToCardList(player, DECK, 0);
}
