#include "../game/story_tables.h"

/* The lists of decks per person, one after another: a count, then that many deck numbers.
 * List 10 is 49, 48; in the European version it is 48, 49. Deck_ChooseForPerson differs there
 * too. */
const unsigned short gDeckPersonLists[92] = {
    0, 3, 5, 6, 7, 2, 10, 11, 2, 14, 15, 3, 18, 19,
    20, 3, 26, 27, 23, 7, 30, 31, 32, 33, 34, 35, 36, 3,
    107, 108, 109, 2, 44, 110, 2, 46, 110, 2, 49, 48, 2, 50,
    51, 2, 54, 55, 2, 57, 58, 2, 60, 61, 2, 64, 65, 2,
    84, 85, 2, 87, 88, 2, 90, 91, 2, 93, 94, 2, 96, 97,
    3, 100, 101, 102, 2, 103, 104, 2, 98, 98, 2, 22, 24, 2,
    24, 23, 2, 21, 22, 2, 28, 35,
};
