#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithCardsInOpposingHand(Ov002Effect *effect) {
    int handCount = (int)gOv002_Duel.players[(1 - effect->player) & 1].handCount;

    return handCount != 0;
}
