#include "../game/ov002_player_fields.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"

/* Exchanges the player's deck and grave, with their counts. */
void Ov002_SwapDeckAndGrave(int player) {
    int i;
    int side = player & 1;
    int deckCount = gOv002_Duel_DeckCount[side].value;
    int graveCount = gOv002_Duel_GraveCount[side].value;

    i = (deckCount > graveCount ? deckCount : graveCount) - 1;
    if (i >= 0) {
        Ov002Player *record = &gOv002_Duel.players[side];
        Ov002CardWord *grave = record->grave + i;
        Ov002CardWord *deck = record->deck + i;
        do {
            Ov002_SwapCardWords(deck, grave);
            grave--;
            deck--;
        } while (--i >= 0);
    }
    gOv002_Duel_DeckCount[side].value = graveCount;
    gOv002_Duel_GraveCount[side].value = deckCount;
}
