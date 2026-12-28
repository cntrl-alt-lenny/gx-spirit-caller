#include "../game/ov002_effect_steps.h"

extern int Ov002_CanSpecialSummon(int player);

/* Flag 18 is the one of the card's own slot. */
int Ov002_CanActivateSummonFromListIfFlagClear(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if ((SLOT(effect->player, effect->slot).flags >> 18) & 1) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) > 0;
}
