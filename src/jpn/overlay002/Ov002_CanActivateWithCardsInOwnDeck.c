#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf09c[];

int Ov002_CanActivateWithCardsInOwnDeck(Ov002Effect *effect) {
    int player = (effect->player ^ effect->swapPlayer) & 1;

    return *(int *)(data_ov002_022cf09c + player * (int)sizeof(Ov002Player)) != 0;
}
