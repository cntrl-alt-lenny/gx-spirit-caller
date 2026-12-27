#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateInMainPhaseOne(void) {
    return DUEL.phase == 2;
}
