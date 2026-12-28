#include "../game/deck.h"

const char *Deck_GetFile(int index) {
    return gDeckRecords[index].path;
}
