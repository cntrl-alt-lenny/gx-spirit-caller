#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, int);
extern int Ov002_FindInGrave(unsigned player, unsigned copy);

int Ov002_CanActivateStandbySelfRevival(Ov002Effect *effect, int context) {
    if (effect->event == 2) {
        if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
            return 0;
        }
        return Ov002_FindInGrave(effect->player, effect->copy) >= 0;
    }
    return 0;
}
