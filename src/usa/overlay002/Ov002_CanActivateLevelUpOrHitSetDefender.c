#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateLevelUpWithTurnMark(Ov002Effect *effect, int context);
extern int Ov002_CanActivateAgainstFaceDownDefender(void);

int Ov002_CanActivateLevelUpOrHitSetDefender(Ov002Effect *effect, int context) {
    if (effect->event == 5) {
        return Ov002_CanActivateLevelUpWithTurnMark(effect, context);
    }
    return Ov002_CanActivateAgainstFaceDownDefender();
}
