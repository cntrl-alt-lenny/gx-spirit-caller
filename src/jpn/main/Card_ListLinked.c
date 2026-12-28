#include "../game/card_data.h"

/* A link names either another card or a test for a group of cards.
 * With no output buffer, stop at the first card the player has obtained. */
typedef int (*CardTest)(int cardId);
enum { LINK_COUNT = 412, TEST_COUNT = 35 };
extern const CardTest gCardLinkGroupTests[TEST_COUNT];

int Card_ListLinked(int cardId, unsigned short *out) {
    int row;
    CardLink *pairs;
    CardTest test;
    int count;
    /* The original accepts 35 too. No EUR link uses that index. */
    int matches[36];
    int index;
    int link;

    pairs = gCardData.cards->links;
    count = 0;
    for (index = 0; index < (unsigned int)TEST_COUNT; index++) {
        matches[index] = gCardLinkGroupTests[index](cardId);
    }
    index = gCardTableLength;
    for (link = 0; link < LINK_COUNT; link++) {
        unsigned int first = pairs[link].first;

        if (cardId == first) {
            unsigned int second = pairs[link].second;

            if (second < 36) {
                test = gCardLinkGroupTests[second];
                for (row = 1; row < index; row++) {
                    unsigned int card = Card_GetId(row);

                    if (Card_WasObtained(card) && test(card)) {
                        if (!out) {
                            return 1;
                        }
                        out[count++] = card;
                    }
                }
            } else if (Card_WasObtained(second)) {
                if (!out) {
                    return 1;
                }
                out[count++] = second;
            }
        } else if (cardId == pairs[link].second) {
            if (Card_WasObtained(first)) {
                if (!out) {
                    return 1;
                }
                out[count++] = first;
            }
        } else if (pairs[link].second < 36 && matches[pairs[link].second] &&
                   Card_WasObtained(first)) {
            if (!out) {
                return 1;
            }
            out[count++] = first;
        }
    }
    return count;
}
