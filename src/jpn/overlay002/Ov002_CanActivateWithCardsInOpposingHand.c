#include "../game/ov002_effect_steps.h"

extern char gOv002_HandCounts[];

int Ov002_CanActivateWithCardsInOpposingHand(Ov002Effect *effect) {
    int handCount = *(int *)(gOv002_HandCounts + ((1 - effect->player) & 1) *
            (int)sizeof(Ov002Player));

    return handCount != 0;
}
