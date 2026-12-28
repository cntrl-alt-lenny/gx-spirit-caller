#include "../game/ov002_duel.h"

extern char gOv002_Duel_DeckCount[];
extern void Ov002_SwapCardWords(int *a, int *b);

void Ov002_ReverseDeck(int player)
{
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    int i = 0;
    int count = *(int *)(gOv002_Duel_DeckCount + offset);
    int half = count / 2;
    int *deck;
    int *card;

    if (half > 0) {
        card = (int *)((char *)&gOv002_Duel + offset + 0x260);
        deck = card;
        do {
            Ov002_SwapCardWords(card, deck + (count - 1 - i));
            i++;
            card++;
        } while (i < half);
    }
}
