#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInHand(u32 player, u32 copy);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

/* The effect's own copy must still be in the hand, with a free zone for its summon. */
int Ov002_CanSummonSourceFromHand(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_FindInHand(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, context);
}
