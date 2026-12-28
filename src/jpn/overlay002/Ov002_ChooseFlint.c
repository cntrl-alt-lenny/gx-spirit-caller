/* Ov002_ChooseFlint: guard chain -- bail -1 if Ov002_FindFreeSpellZone(self->b0)
 * is -1, bail -1 if Ov002_CountFittingSlots(self) is 0, else tail-call
 * Ov002_ChooseFieldTarget(self, b). */
#include "ov002_core.h"
extern int Ov002_FindFreeSpellZone(int self);
extern int Ov002_CountFittingSlots(void *effect);
struct Ov002Effect;
extern int Ov002_ChooseFieldTarget(void *effect, void *previous);

int Ov002_ChooseFlint(struct Ov002Self *self, struct Ov002Effect *b) {
    if (Ov002_FindFreeSpellZone(self->b0) == -1) return -1;
    if (Ov002_CountFittingSlots(self) == 0) return -1;
    return Ov002_ChooseFieldTarget(self, b);
}
