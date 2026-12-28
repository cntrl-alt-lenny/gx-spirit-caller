#include "../game/ov002_chain.h"

/* The opponent has a card in the hand or in the Deck. */
int Ov002_CanActivateAbyssalDesignator(Ov002Effect *effect) {
    int opponent = (1 - effect->player) & 1;
    int hasCards = 1;

    if (DUEL.players[opponent].handCount == 0 && DUEL.players[opponent].deckCount == 0) {
        hasCards = 0;
    }
    return hasCards;
}
