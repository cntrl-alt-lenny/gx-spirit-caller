#include "../game/ov002_effect.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

/* Bit 15 at offset 2 selects the spell or trap to destroy instead of the monster to send. */

int Ov002_FitsSlotSendMonsterOrDestroySpellTrap(Ov002Effect *self, int a, int b) {
    if (((unsigned int)self->locationFlags << 16) >> 31) {
        return Ov002_FitsSlotDestroyOtherSpellTrap(self, a, b);
    }
    return Ov002_FitsSlotSendSpecifiedOwnMonster(self, a, b);
}
