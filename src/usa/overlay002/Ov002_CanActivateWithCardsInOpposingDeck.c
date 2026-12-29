#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithCardsInOpposingDeck(Ov002Effect *effect) {
    int deckCount = (int)gOv002_Duel.players[(1 - effect->player) & 1].deckCount;

    return deckCount != 0;
}
