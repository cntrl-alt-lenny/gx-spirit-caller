#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"

extern int gOv002_Duel_DeckCount[];
extern int gOv002_Duel_GraveCount[];

/* Exchanges the player's deck and grave, with their counts. */
void Ov002_SwapDeckAndGrave(int player) {
    int i;
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    /* Separate bases for deckCount and graveCount preserve the original indexed loads. */
    int deckCount = *(int *)((char *)gOv002_Duel_DeckCount + offset);
    int graveCount = *(int *)((char *)gOv002_Duel_GraveCount + offset);

    i = (deckCount > graveCount ? deckCount : graveCount) - 1;
    if (i >= 0) {
        Ov002Player *record = (Ov002Player *)((char *)&gOv002_Duel + offset);
        Ov002CardWord *grave = record->grave + i;
        Ov002CardWord *deck = record->deck + i;
        do {
            Ov002_SwapCardWords(deck, grave);
            grave--;
            deck--;
        } while (--i >= 0);
    }
    *(int *)((char *)gOv002_Duel_DeckCount + offset) = graveCount;
    *(int *)((char *)gOv002_Duel_GraveCount + offset) = deckCount;
}
