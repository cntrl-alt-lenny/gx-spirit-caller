#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];

int Ov002_CanActivateWithCardsInOwnDeck(Ov002Effect *effect) {
    int player = (effect->player ^ effect->swapPlayer) & 1;

    return *(int *)(gOv002_Duel_DeckCount + player * (int)sizeof(Ov002Player)) != 0;
}
