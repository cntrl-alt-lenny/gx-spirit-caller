#include "../game/ov002_effect_steps.h"

extern int Ov002_StartPayLifePoints(void *effect, int);
extern int Ov002_StartMarkOncePerTurn(void *effect, int);

int Ov002_StartPayLifePointsAndMarkUse(Ov002Effect *effect, int previous) {
    Ov002_StartPayLifePoints(effect, previous);
    Ov002_StartMarkOncePerTurn(effect, previous);
    return 1;
}
