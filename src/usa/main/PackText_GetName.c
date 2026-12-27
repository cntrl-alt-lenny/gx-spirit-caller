#include "../game/card_data.h"

char *PackText_GetName(int index) {
    PackFiles *files = gCardData.packs;

    /* Indexing the pairs as words keeps the original two shifts. */
    return files->names + files->words[index * 2];
}
