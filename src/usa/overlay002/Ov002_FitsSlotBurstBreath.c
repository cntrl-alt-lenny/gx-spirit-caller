#include "../game/ov002_effect.h"

/* After the tribute, test monsters for destruction. */

extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotBurstBreath(Ov002Effect *self, int player, int slot) {
    if (self->testStage) {
        return Ov002_FitsSlotFaceUpMonsterForMassDestruction(self, player, slot);
    }
    return Ov002_FitsSlotTributeByStats(self, player, slot);
}
