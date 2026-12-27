#include "../game/ov002_effect_steps.h"

extern char data_ov002_022cf098[];
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, int);
extern int Ov002_CanActivateWithDiscardCost(Ov002Effect *effect, int);

int Ov002_CanActivateDiscardOnceWithEnemyHand(Ov002Effect *effect, int context) {
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    if (Ov002_CanActivateWithDiscardCost(effect, context) == 0) {
        return 0;
    }
    return *(int *)(data_ov002_022cf098 + ((1 - effect->player) & 1) * 0x868) != 0;
}
