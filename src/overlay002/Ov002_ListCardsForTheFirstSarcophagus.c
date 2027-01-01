#include "game/ov002_list.h"

/* With a card ID: the copies of that card in the hand and the Deck. With 0: the monster that the
 * effect summons. */
void Ov002_ListCardsForTheFirstSarcophagus(int player, int effectId, int cardId) {
    if (cardId != 0) {
        Ov002_ListCardsForExactIdInHandOrDeck(player, effectId, cardId);
        return;
    }
    Ov002_ListCardsForNamedHandOrDeckSummon(player, effectId, cardId);
}
