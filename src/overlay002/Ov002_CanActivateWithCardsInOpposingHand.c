#include "game/ov002_effect_steps.h"

extern char data_ov002_022cf178[];

int Ov002_CanActivateWithCardsInOpposingHand(Ov002Effect *effect) {
    int handCount = *(int *)(data_ov002_022cf178 + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    return handCount != 0;
}
