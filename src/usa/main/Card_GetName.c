#include "../game/card_data.h"

char *Card_GetName(int id) {
    CardFiles *files = gCardData.cards;
    int index = Card_GetIndex(id);

    /* Indexing the pairs as words keeps the original two shifts. */
    return files->names + files->words[index * 2];
}
