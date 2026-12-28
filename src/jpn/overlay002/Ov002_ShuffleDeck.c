#include "../game/ov002_field.h"

typedef struct {
    int value;
} Word;

extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_SwapCardWords(Word *a, Word *b);

void Ov002_ShuffleDeck(int player) {
    Word *deck;
    int i = (int)DUEL.players[player & 1].deckCount - 1;

    if (i < 0) {
        return;
    }
    deck = (Word *)DUEL.players[player & 1].deck;
    do {
        int other = Ov002_Random(i + 1);
        Ov002_SwapCardWords(&deck[i], &deck[other]);
        i--;
    } while (i >= 0);
}
