#include "../game/ov002_effect_steps.h"

extern int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartPayLifePointsAndMarkUse(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_StartPayLifePoints(effect, previous);
    Ov002_StartMarkOncePerTurn(effect, previous);
    return 1;
}
