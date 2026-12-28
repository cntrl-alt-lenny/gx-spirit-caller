#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalLevelUp(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartLevelUpOnEventsTwoOrFive(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->event) {
    case 2:
    case 5:
        return Ov002_StartOptionalLevelUp(effect, previous);
    default:
        return 1;
    }
}
