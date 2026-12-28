#include "../game/ov002_field.h"
#include "game/ov002_extra_cards.h"
#include "game/ov002_decision_cards.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Every Buster Blader in the deck, then in the grave. An active Necrovalley leaves out the grave,
 * unless the player has an active 0x158b. */
void Ov002_ListCardsForEmblemOfDragonDestroyer(int player, int card, int unusedFilter) {
    u32 i;
    int wantedId;                   /* Not set for any other card. */

    if (card == 0x1629) {
        wantedId = BUSTER_BLADER;
    }
    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        if (Card_HasSameName(DUEL.players[player & 1].deck[i].id, wantedId)) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
    if (Ov002_CountActiveCards(NECROVALLEY)) {
        if (!Ov002_CountActiveCardsOf(player, 0x158b, -1)) {
            return;
        }
    }
    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Card_HasSameName(DUEL.players[player & 1].grave[i].id, wantedId)) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
    }
}
