#include "../game/ov002_turn.h"

extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_GetSpecialSummonMask(int player, int copy);

int Ov002_CanSummonFromDeckById(int player, int cardId) {
    int deckIndex;
    Ov002CardWord *card;

    deckIndex = Ov002_FindInDeckById(player, cardId);
    if (deckIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].deck[deckIndex];
    return Ov002_GetSpecialSummonMask(player, COPY_AT(card));
}
