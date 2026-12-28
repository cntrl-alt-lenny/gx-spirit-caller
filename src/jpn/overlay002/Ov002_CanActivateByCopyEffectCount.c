#include "../game/ov002_effect_steps.h"

extern int Ov002_CountCopyEffects(int copy, int effectId);

/* 2 while this copy of the card holds fewer than three effects under its own id, else 1. */
int Ov002_CanActivateByCopyEffectCount(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int count = Ov002_CountCopyEffects(effect->copy, effect->id);

    return count < 3 ? 2 : 1;
}
