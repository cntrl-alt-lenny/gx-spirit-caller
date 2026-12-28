#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateRemoveTwoForSummon(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    if (Ov002_CountListableCards(effect->player, effect->id, 0) < 2) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) == 0) {
        return 0;
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(effect->player, 0x15be) != 0;
}
