#include "game/ov002_effect_steps.h"

extern char data_ov002_022cf17c[];

int Ov002_CanActivateWithCardsInOpposingDeck(Ov002Effect *effect) {
    int deckCount = *(int *)(data_ov002_022cf17c + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    return deckCount != 0;
}
