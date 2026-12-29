#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"

extern char gOv002_Duel_DeckCount[]; /* deckCount of player 0 */

#define DECK_ROW(offset) ((Ov002Player *)((char *)&gOv002_Duel + (offset)))
/* Using the deck row for deckCount folds two address calculations together. */
#define DECK_COUNT(offset) (*(u32 *)(gOv002_Duel_DeckCount + (offset)))

/* Takes one card out of the deck and closes the gap. Returns 0 if there is no such card. */
int Ov002_TakeDeckCardAt(int player, unsigned int index, int *out) {
    int offset = (player & 1) * (int)sizeof(Ov002Player);

    if (index < DECK_COUNT(offset)) {
        Ov002CardWord *card = DECK_ROW(offset)->deck + index;

        Ov002_CopyCardWord((Ov002CardWord *)out, card);
        --DECK_COUNT(offset);
        if (index < DECK_COUNT(offset)) {
            do {
                Ov002_CopyCardWord(DECK_ROW(offset)->deck + index,
                        DECK_ROW(offset)->deck + (index + 1));
                ++index;
            } while (index < DECK_ROW(offset)->deckCount);
        }
        return 1;
    }
    return 0;
}
