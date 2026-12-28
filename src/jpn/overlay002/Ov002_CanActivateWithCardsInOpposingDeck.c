#include "../game/ov002_effect_steps.h"

extern char gOv002_Duel_DeckCount[];

int Ov002_CanActivateWithCardsInOpposingDeck(Ov002Effect *effect) {
    int deckCount = *(int *)(gOv002_Duel_DeckCount + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    return deckCount != 0;
}
