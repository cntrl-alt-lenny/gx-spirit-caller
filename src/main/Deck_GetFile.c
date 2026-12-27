#include "game/deck.h"

const char *Deck_GetFile(int index) {
    return data_020b52d0[index].path;
}
