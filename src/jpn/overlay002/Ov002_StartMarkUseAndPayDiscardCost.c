#include "../game/ov002_effect_steps.h"

extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_StartDiscardCost(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartMarkUseAndPayDiscardCost(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_StartMarkOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    return Ov002_StartDiscardCost(effect, previous) != 0;
}
