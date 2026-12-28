#include "../game/ov002_duel.h"

extern int gOv002_Duel_DeckCount[];
extern int gOv002_Duel_GraveCount[];
extern void Ov002_SwapCardWords(int *a, int *b);

/* Exchanges the player's deck and grave, with their counts. */
void Ov002_SwapDeckAndGrave(int player) {
    int i;
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    int deckCount = *(int *)((char *)gOv002_Duel_DeckCount + offset);
    int graveCount = *(int *)((char *)gOv002_Duel_GraveCount + offset);

    i = (deckCount > graveCount ? deckCount : graveCount) - 1;
    if (i >= 0) {
        char *record = (char *)&gOv002_Duel + offset;
        int *grave = (int *)(record + 0x418) + i;
        int *deck = (int *)(record + 0x260) + i;
        do {
            Ov002_SwapCardWords(deck, grave);
            grave--;
            deck--;
        } while (--i >= 0);
    }
    *(int *)((char *)gOv002_Duel_DeckCount + offset) = graveCount;
    *(int *)((char *)gOv002_Duel_GraveCount + offset) = deckCount;
}
