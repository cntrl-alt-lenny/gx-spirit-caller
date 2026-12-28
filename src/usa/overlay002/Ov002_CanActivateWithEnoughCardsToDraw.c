#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];

/* The acting player's Deck must hold the cards drawn: 3 for Graceful Charity, 2 for Pot of
 * Greed, 1 otherwise. */
int Ov002_CanActivateWithEnoughCardsToDraw(Ov002Effect *effect) {
    int needed;
    int player;
    int deckCount;
    switch (effect->id) {
    case GRACEFUL_CHARITY:
        needed = 3;
        break;
    case POT_OF_GREED:
        needed = 2;
        break;
    default:
        needed = 1;
        break;
    }
    player = (effect->player ^ effect->swapPlayer) & 1;
    deckCount = *(int *)(gOv002_Duel_DeckCount + player * (int)sizeof(Ov002Player));
    return (unsigned)deckCount >= (unsigned)needed;
}
