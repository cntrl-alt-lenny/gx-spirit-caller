#include "game/deck.h"

char *Deck_GetName(int index) {
    return GameText_Get(data_020b52d0[index].name + DECK_NAME_BASE);
}
