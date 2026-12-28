#include "../game/ov002_turn.h"

extern int Ov002_FindInExtraDeckById(int player, int cardId);
extern int Ov002_GetSpecialSummonMask(int player, int copy);

int Ov002_CanSummonFromExtraDeckById(int player, int cardId) {
    int extraIndex;
    Ov002CardWord *card;

    extraIndex = Ov002_FindInExtraDeckById(player, cardId);
    if (extraIndex < 0) {
        return 0;
    }
    card = &DUEL.players[player & 1].extra[extraIndex];
    return Ov002_GetSpecialSummonMask(player, COPY_AT(card));
}
