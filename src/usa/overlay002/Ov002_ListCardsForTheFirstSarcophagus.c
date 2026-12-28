/* Ov002_ListCardsForTheFirstSarcophagus: 3-arg dispatch — `arg3 ? T1(...) : T2(...)`. */

extern void Ov002_ListCardsForExactIdInHandOrDeck(int player, int unused, int card);
extern void Ov002_ListCardsForNamedHandOrDeckSummon(int player, int effectId, int filter);

void Ov002_ListCardsForTheFirstSarcophagus(int a, int b, int c) {
    if (c != 0) {
        Ov002_ListCardsForExactIdInHandOrDeck(a, b, c);
        return;
    }
    Ov002_ListCardsForNamedHandOrDeckSummon(a, b, c);
}
