#include "../game/ov002_effect.h"

/* Bit 15 at offset 2 selects the spell or trap to destroy instead of the monster to send. */

extern int Ov002_FitsSlotDestroyOtherSpellTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotSendSpecifiedOwnMonster(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotSendMonsterOrDestroySpellTrap(Ov002Effect *self, int a, int b) {
    if (((unsigned int)self->locationFlags << 16) >> 31) return Ov002_FitsSlotDestroyOtherSpellTrap(self, a, b);
    return Ov002_FitsSlotSendSpecifiedOwnMonster(self, a, b);
}
