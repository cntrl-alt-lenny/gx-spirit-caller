#include "../game/ov002_list.h"

/* Ov002_ListCardsForTheFirstSarcophagus: 3-arg dispatch — `arg3 ? T1(...) : T2(...)`. */

void Ov002_ListCardsForTheFirstSarcophagus(int a, int b, int c) {
    if (c != 0) {
        Ov002_ListCardsForExactIdInHandOrDeck(a, b, c);
        return;
    }
    Ov002_ListCardsForNamedHandOrDeckSummon(a, b, c);
}
