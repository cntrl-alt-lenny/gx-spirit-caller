#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartPayLifePointsAndMarkUse(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_StartPayLifePoints(effect, previous);
    Ov002_StartMarkOncePerTurn(effect, previous);
    return 1;
}
