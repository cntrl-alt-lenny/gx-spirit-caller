#include "../game/ov002_effect_steps.h"

extern int Ov002_CopyHasEffect(int copy, int effectId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_FindInGrave(int player, int copy);

/* The copy must not carry this card's effect yet, a zone must be free for the summon, and the copy
 * must be in the Graveyard. */
int Ov002_CanActivateReviveUnmarkedSelf(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CopyHasEffect(effect->copy, effect->id) != 0) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    return Ov002_FindInGrave(effect->player, effect->copy) >= 0;
}
