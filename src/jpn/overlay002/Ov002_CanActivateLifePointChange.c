#include "../game/ov002_effect_steps.h"

extern void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);

int Ov002_CanActivateLifePointChange(Ov002Effect *effect) {
    int buf[2];

    Ov002_ComputeEffectLifePointChanges(effect, buf);
    return buf[0] != 0 || buf[1] != 0;
}
