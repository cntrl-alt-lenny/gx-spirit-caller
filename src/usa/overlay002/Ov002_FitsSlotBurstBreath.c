#include "../game/ov002_effect.h"
#include "../game/ov002_target_monster.h"

/* After the tribute, test monsters for destruction. */

int Ov002_FitsSlotBurstBreath(Ov002Effect *self, int player, int slot) {
    if (self->testStage) {
        return Ov002_FitsSlotFaceUpMonsterForMassDestruction(self, player, slot);
    }
    return Ov002_FitsSlotTributeByStats(self, player, slot);
}
