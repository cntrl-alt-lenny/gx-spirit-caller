#include "../game/ov002_duel.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateDiscardOnceWithEnemyHand(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithDiscardCost(effect, context) == 0) {
        return 0;
    }
    return (int)gOv002_Duel.players[(1 - effect->player) & 1].handCount != 0;
}
