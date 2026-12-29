#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartMarkUseAndPayDiscardCost(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_StartMarkOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    return Ov002_StartDiscardCost(effect, previous) != 0;
}
