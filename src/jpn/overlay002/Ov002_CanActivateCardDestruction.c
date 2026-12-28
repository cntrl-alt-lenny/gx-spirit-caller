#include "../game/ov002_effect_steps.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);

/* The player's deck must hold as many cards as the hand without this card. With no other card in
 * hand, the opponent must have one. */
int Ov002_CanActivateCardDestruction(Ov002Effect *effect) {
    int otherCards = Ov002_CountHandExceptSource(effect, effect->player);

    if (DUEL.players[effect->player & 1].deckCount < (u32)otherCards) {
        return 0;
    }
    if (otherCards == 0 && DUEL.players[(1 - effect->player) & 1].handCount == 0) {
        return 0;
    }
    return 1;
}
