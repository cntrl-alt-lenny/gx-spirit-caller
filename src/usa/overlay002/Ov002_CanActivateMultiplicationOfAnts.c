#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

/* Event 35 needs two free monster zones and returns 2 on success. */
int Ov002_CanActivateMultiplicationOfAnts(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, ARMY_ANT_TOKEN) == 0) {
        return 0;
    }
    if (effect->event == 35) {
        if (Ov002_CountFreeMonsterZonesFor(effect, effect->player) < 2) {
            return 0;
        }
        return 2;
    }
    return 1;
}
