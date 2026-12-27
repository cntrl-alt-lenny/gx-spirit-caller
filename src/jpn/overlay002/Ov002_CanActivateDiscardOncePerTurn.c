#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateOncePerTurn(int effect, int);
extern int Ov002_CanActivateWithDiscardCost(int effect, int);

int Ov002_CanActivateDiscardOncePerTurn(int effect, int context) {
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, context) != 0;
}
