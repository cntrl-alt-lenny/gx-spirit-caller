#include "../game/ov002_effect.h"
#include "game/card_ids.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateFiendsSanctuary(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(effect->player, METAL_FIEND_TOKEN) != 0;
}
