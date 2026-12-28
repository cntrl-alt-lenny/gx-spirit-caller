#include "../game/ov002_effect.h"

/* The ID at offset 10 chooses the target test. Other IDs use Ov002_FitsSlotTributeByStats. */

extern int Ov002_FitsSlotDestroyMonsterTarget(Ov002Effect *effect, int player, int targetSlot);
extern int Ov002_FitsSlotDestroyOtherSpellTrap(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotTributeOrDestroyByTributeId(Ov002Effect *self, int player, int idx) {
    switch (self->targets[1]) {
    case 0x1706:
        return Ov002_FitsSlotDestroyMonsterTarget(self, player, idx);
    case 0x1709:
        return Ov002_FitsSlotDestroyOtherSpellTrap(self, player, idx);
    default:
        return Ov002_FitsSlotTributeByStats(self, player, idx);
    }
}
