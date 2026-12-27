#include "game/deck.h"

int Deck_GetDuelist(int index) {
    return Duelist_GetForPerson(data_020b52d0[index].person);
}
