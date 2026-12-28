#include "../game/ov002_chain.h"

/* A card in the player's Deck or in the opponent's hand. */
int Ov002_CanActivateNecklaceOfCommand(Ov002Effect *effect) {
    unsigned int player = effect->player;

    if (DUEL.players[player & 1].deckCount != 0) {
        goto yes;
    }
    if (DUEL.players[(1 - player) & 1].handCount == 0) {
        return 0;
    }
yes:
    return 1;
}
