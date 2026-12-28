#include "../game/ov002_field.h"

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_SwapCardWords(Ov002CardWord *a, Ov002CardWord *b);

void Ov002_ShuffleDeck(int player) {
    Ov002CardWord *deck;
    int i = (int)DUEL.players[player & 1].deckCount - 1;

    if (i < 0) {
        return;
    }
    deck = DUEL.players[player & 1].deck;
    do {
        int other = Ov002_Random(i + 1);
        Ov002_SwapCardWords(&deck[i], &deck[other]);
        i--;
    } while (i >= 0);
}
