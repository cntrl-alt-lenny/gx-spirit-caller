#include "../game/ov002_effect_steps.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);

/* Needs a card in the player's Deck, one in the other player's hand and one besides this card in
 * the player's own hand. */
int Ov002_CanActivateDraggedDownIntoTheGrave(Ov002Effect *effect) {
    int player = effect->player;

    if (DUEL.players[player & 1].deckCount == 0) {
        return 0;
    }
    if (DUEL.players[(1 - player) & 1].handCount != 0) {
        if (Ov002_CountHandExceptSource(effect, player) > 0) {
            return 1;
        }
    }
    return 0;
}
