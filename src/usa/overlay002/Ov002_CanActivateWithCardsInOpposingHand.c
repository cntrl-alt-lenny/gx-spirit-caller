#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];

int Ov002_CanActivateWithCardsInOpposingHand(Ov002Effect *effect) {
    int handCount = *(int *)(data_ov002_022cf098 + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    return handCount != 0;
}
