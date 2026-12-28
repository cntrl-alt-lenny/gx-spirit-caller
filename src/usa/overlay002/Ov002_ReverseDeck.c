#include "../game/ov002_duel.h"

extern char gOv002_Duel_DeckCount[];
extern void Ov002_SwapCardWords(Ov002CardWord *a, Ov002CardWord *b);

void Ov002_ReverseDeck(int player)
{
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    int i = 0;
    int count = *(int *)(gOv002_Duel_DeckCount + offset);
    int half = count / 2;
    Ov002CardWord *deck;
    Ov002CardWord *card;

    if (half > 0) {
        card = (Ov002CardWord *)((char *)&gOv002_Duel + offset + 0x260);
        deck = card;
        do {
            Ov002_SwapCardWords(card, deck + (count - 1 - i));
            i++;
            card++;
        } while (i < half);
    }
}
