#include "game/ov002_effect.h"
#include "game/ov002_effects.h"
#include "game/ov002_slot_effects.h"
#include "game/ov002_slot_stats.h"

/* The card carries no Union Monster yet, and a back-row zone is free. */
int Ov002_CanActivateEquipWithoutExistingUnion(Ov002Effect *effect) {
    if (Ov002_FindAttachedUnion(effect->player, effect->slot, 0) != NO_LINK) {
        return 0;
    }
    return Ov002_FindFreeSpellZone(effect->player) >= 0;
}
