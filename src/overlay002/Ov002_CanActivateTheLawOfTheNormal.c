/* Ov002_CanActivateTheLawOfTheNormal: C-39 — unless the event is 0x23, require
 * helper(self,player)==5; return 2 (shared epilogue, inverted polarity). */
#include "game/ov002_effect.h"

extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
int Ov002_CanActivateTheLawOfTheNormal(Ov002Effect *self) {
    if (self->event != 0x23) {
        if (Ov002_CountFittingSlotsOf(self, self->player) != 5) return 0;
    }
    return 2;
}
