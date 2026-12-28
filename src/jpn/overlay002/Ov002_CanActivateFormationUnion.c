#include "../game/ov002_effect.h"
/* Ov002_CanActivateFormationUnion: state-machine step; two guarded
 * Ov002_CountFittingSlots checks around a Ov002_CanActivateSpecialSummonWithFreeZone call. */
typedef unsigned short u16;
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateFormationUnion(Ov002Effect *self, Ov002Effect *arg1) {
    self->targets[2] = 1;
    if (Ov002_FindFreeSpellZone(self->player) >= 0) {
        if (Ov002_CountFittingSlots(self) != 0) return 2;
    }
    self->targets[2] = 2;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) != 0) {
        if (Ov002_CountFittingSlots(self) != 0) return 2;
    }
    return 0;
}
