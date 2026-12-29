#include "../game/ov002_effect.h"
#include "../game/ov002_target_slot.h"

/* After returning the chosen monster to hand, the resolver sets the flag in targets[1]
 * to switch the filter to Spells and Traps. */

int Ov002_FitsSlotAWingbeatOfGiantDragon(Ov002Effect *self, int a, int b) {
    if (self->targets[1]) {
        return Ov002_FitsSlotDestroyAllOtherSpellTraps(self, a, b);
    } else {
        return Ov002_FitsSlotOwnFaceUpGroupEffect(self, a, b);
    }
}
