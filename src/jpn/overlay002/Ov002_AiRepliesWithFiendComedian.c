#include "../game/ov002_ai.h"

/* Yes when the opponent's Graveyard holds 3 or more cards, and fewer than the computer player's
 * Deck holds. */
int Ov002_AiRepliesWithFiendComedian(Ov002Effect *effect) {
    int player = effect->player;
    u32 opponentGrave = DUEL.players[(1 - player) & 1].graveCount;
    u32 ownDeck = DUEL.players[player & 1].deckCount;

    if (opponentGrave >= ownDeck) {
        return 0;
    }
    return (int)opponentGrave >= 3 ? 1 : 0;
}
