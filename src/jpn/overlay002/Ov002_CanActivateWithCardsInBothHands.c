#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateWithCardsInBothHands(Ov002Effect *effect) {
    int handCount = (int)gOv002_Duel.players[(1 - effect->player) & 1].handCount;

    if (handCount != 0) {
        if (Ov002_CountHandExceptSource(effect, effect->player) > 0) {
            return 1;
        }
    }
    return 0;
}
