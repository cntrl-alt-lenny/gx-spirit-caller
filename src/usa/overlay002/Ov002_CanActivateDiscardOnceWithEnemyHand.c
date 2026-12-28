#include "../game/ov002_effect_steps.h"

extern char gOv002_HandCounts[];
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateDiscardOnceWithEnemyHand(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithDiscardCost(effect, context) == 0) {
        return 0;
    }
    return *(int *)(gOv002_HandCounts + ((1 - effect->player) & 1) * 0x868) != 0;
}
