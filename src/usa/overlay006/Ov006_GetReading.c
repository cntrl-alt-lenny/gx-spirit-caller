#include "../game/ov006_core.h"

char *Ov006_GetReading(CardStore *store, int card) {
    int index = Card_GetIndex(card);
    int (*readingIndex)[2] = store->readingIndex;

    return store->readings + readingIndex[index][0];
}
