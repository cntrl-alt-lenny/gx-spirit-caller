#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_CanActivateEquipWithoutExistingUnion: gate on Ov002_FindAttachedUnion(player, slot, 0) == 0xffff,
 * then return Ov002_FindFreeSpellZone(player) >= 0. */

int Ov002_CanActivateEquipWithoutExistingUnion(Ov002Effect *self) {
    if (Ov002_FindAttachedUnion(self->player, self->slot, 0) != 0xffff) {
        return 0;
    }
    return Ov002_FindFreeSpellZone(self->player) >= 0;
}
