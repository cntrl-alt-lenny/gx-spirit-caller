#include "../game/ov002_effect.h"

extern int Ov002_CanActivateSummonFromDeckOrList(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateBondingH2O(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanActivateSummonFromDeckOrList(self, arg1) == 0) {
        return 0;
    }
    if (self->event != 0x23) {
        self->targets[2] = 0;
        if (Ov002_CountFittingSlots(self) < 2) {
            return 0;
        }
        self->targets[2] = 2;
        if (Ov002_CountFittingSlots(self) == 0) {
            return 0;
        }
    } else {
        if (Ov002_CountFreeMonsterZonesFor(self,self->player) == 0) {
            return 0;
        }
    }
    return 2;
}
