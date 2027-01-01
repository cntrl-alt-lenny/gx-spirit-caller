#include "game/ov002_effect.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_summon_rules.h"

/* The player may Special Summon, and the card itself can go to the Graveyard. */
int Ov002_CanActivateCathedralOfNobles(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanSlotGoToGrave(effect->player, effect->slot) != 0;
}
