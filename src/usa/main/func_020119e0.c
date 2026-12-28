#include "../game/deck.h"

char *Deck_GetName(int index) {
    return GameText_Get(gDeckRecords[index].name + DECK_NAME_BASE);
}
