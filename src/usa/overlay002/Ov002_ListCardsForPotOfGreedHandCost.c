#include "game/card_ids.h"
#include "../game/ov002_field.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the hand card if it is a Pot of Greed that would go to the graveyard. */
void Ov002_ListCardsForPotOfGreedHandCost(int player, int unusedCardId, int index) {
    if (Card_HasSameName(DUEL.players[player & 1].hand[index].id, POT_OF_GREED) == 0) {
        return;
    }
    if (Ov002_GoesToGrave(COPY(DUEL.players[player & 1].hand[index])) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, index);
}
