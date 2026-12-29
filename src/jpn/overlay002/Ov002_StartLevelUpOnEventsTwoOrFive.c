#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartLevelUpOnEventsTwoOrFive(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->event) {
    case 2:
    case 5:
        return Ov002_StartOptionalLevelUp(effect, previous);
    default:
        return 1;
    }
}
