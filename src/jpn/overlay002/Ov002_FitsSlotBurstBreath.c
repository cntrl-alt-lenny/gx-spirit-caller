#include "../game/ov002_effect.h"

/* A non-zero high byte at offset 6 switches the test from tribute to destruction. */

extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotTributeByStats(Ov002Effect *effect, int player, int slot);

int Ov002_FitsSlotBurstBreath(Ov002Effect *self, int a, int b) {
    if (self->unk7) return Ov002_FitsSlotFaceUpMonsterForMassDestruction(self, a, b);
    return Ov002_FitsSlotTributeByStats(self, a, b);
}
