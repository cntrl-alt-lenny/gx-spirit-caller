#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

/* The ID at offset 10 chooses the target test. Other IDs use Ov002_FitsSlotTributeByStats. */

int Ov002_FitsSlotTributeOrDestroyByTributeId(Ov002Effect *self, int player, int idx) {
    switch (self->targets[1]) {
    case TORPEDO_FISH:
        return Ov002_FitsSlotDestroyMonsterTarget(self, player, idx);
    case CANNONBALL_SPEAR_SHELLFISH:
        return Ov002_FitsSlotDestroyOtherSpellTrap(self, player, idx);
    default:
        return Ov002_FitsSlotTributeByStats(self, player, idx);
    }
}
