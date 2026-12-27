#include "../game/deck.h"

const char *Deck_GetFile(int index) {
    return data_020b51dc[index].path;
}
