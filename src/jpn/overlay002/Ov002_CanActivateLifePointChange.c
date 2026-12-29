#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"

int Ov002_CanActivateLifePointChange(Ov002Effect *effect) {
    int buf[2];

    Ov002_ComputeEffectLifePointChanges(effect, buf);
    return buf[0] != 0 || buf[1] != 0;
}
