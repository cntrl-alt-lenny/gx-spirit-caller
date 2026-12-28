#include "../game/deck.h"

int Deck_GetDuelist(int index) {
    return Duelist_GetForPerson(gDeckRecords[index].person);
}
