#include "../game/ov002_duel.h"

extern char gOv002_Duel_DeckCount[]; /* deckCount of player 0 */

/* Using the deck row for deckCount folds two address calculations together. */
#define DECK_COUNT(offset) (*(u32 *)(gOv002_Duel_DeckCount + (offset)))
#define DECK_CARDS(offset) (((Ov002Player *)((char *)&gOv002_Duel + (offset)))->deck)

/* The count is read again after the call: that is needed to match. */
void Ov002_PutOnBottomOfDeck(int player, const Ov002CardWord *card) {
    int offset = (player & 1) * sizeof(Ov002Player);
    u32 count = DECK_COUNT(offset);

    Ov002_CopyCardWord(DECK_CARDS(offset) + count, card);
    DECK_COUNT(offset) = DECK_COUNT(offset) + 1;
}
