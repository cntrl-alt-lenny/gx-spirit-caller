#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithCardsInOwnDeck(Ov002Effect *effect) {
    int player = (effect->player ^ effect->swapPlayer) & 1;

    return (int)gOv002_Duel.players[player].deckCount != 0;
}
