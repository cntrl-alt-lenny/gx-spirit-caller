#include "../game/ov006_core.h"

#define MAX_PACK_CARDS 60
#define FIRST_GOD 4998                      /* the card numbers 4998 to 5000 */

/* Makes the rows of the list: all cards, and the packs that the player knows. The three gods
 * and card 7039 count in the numbers of all cards but not for the percentage. */
int Ov006_CountPackCards(PackPage *page) {
    int cards[MAX_PACK_CARDS];
    int total;
    int owned;
    int specialTotal;
    int specialOwned;
    int i;
    int count;
    int pack;
    PackRow *row;

    i = 0;
    total = 0;
    owned = 0;
    count = gCardTableLength - 1;
    specialTotal = 0;
    specialOwned = 0;
    page->rowCount = 0;
    do {
        int card = Card_GetId(i + 1);

        if (Card_IsToken(card) == 0) {
            if (card == FIRST_GOD || card == FIRST_GOD + 1 || card == FIRST_GOD + 2
                || card == 7039) {
                if (Card_WasObtained(card) != 0) {
                    specialOwned++;
                }
                specialTotal++;
            } else {
                if (Card_WasObtained(card) != 0) {
                    owned++;
                }
                total++;
            }
        }
        i++;
    } while (i < count);
    row = &page->rows[page->rowCount];
    row->id = 0;
    row->perMille = total == 0 ? 0 : owned * 1000 / total;
    row->owned = owned + specialOwned;
    row->total = total + specialTotal;
    page->rowCount++;
    for (pack = 0; pack < PACKS; pack++) {
        if (Save_TestPackFlag(pack) != 0) {
            int j;
            int cardCount;
            int ownedCount;

            row = &page->rows[page->rowCount];
            row->id = pack + 1;
            cardCount = Pack_ListCards(pack + 1, cards, MAX_PACK_CARDS);
            ownedCount = 0;
            for (j = 0; j < cardCount; j++) {
                if (Card_WasObtained(cards[j]) != 0) {
                    ownedCount++;
                }
            }
            row->perMille = cardCount == 0 ? 0 : ownedCount * 1000 / cardCount;
            row->owned = ownedCount;
            row->total = cardCount;
            page->rowCount++;
        }
    }
    return 1;
}
