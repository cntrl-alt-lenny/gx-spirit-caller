#include "../game/ov002_effect.h"
/* Ov002_ChooseFlint: guard chain -- bail -1 if Ov002_FindFreeSpellZone(self->player)
 * is -1, bail -1 if Ov002_CountFittingSlots(self) is 0, else tail-call
 * Ov002_ChooseFieldTarget(self, b). */
#include "ov002_core.h"
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CountFittingSlots(Ov002Effect *effect);
extern int Ov002_ChooseFieldTarget(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ChooseFlint(Ov002Effect *self, Ov002Effect *b) {
    if (Ov002_FindFreeSpellZone(self->player) == -1) return -1;
    if (Ov002_CountFittingSlots(self) == 0) return -1;
    return Ov002_ChooseFieldTarget(self, b);
}
