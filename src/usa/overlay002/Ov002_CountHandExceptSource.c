#include "../game/ov002_chain.h"

extern int Ov002_FindInHand(unsigned int player, unsigned int copy);

/* The number of cards in the hand of the effect's player, less one if this card is in player's
 * hand. */
int Ov002_CountHandExceptSource(Ov002Effect *effect, int player) {
    int index = Ov002_FindInHand(player, effect->copy);
    int handCount = DUEL.players[effect->player & 1].handCount;
    return handCount - (index >= 0);
}
