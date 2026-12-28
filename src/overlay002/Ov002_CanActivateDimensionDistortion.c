#include "game/ov002_effect.h"

/* Ov002_CanActivateDimensionDistortion: C-39f — unless b6_11==0x23, bail if table[bit0]
 * != 0; then tail helper(self, arg1). The arg1 pass-through keeps r1
 * live so the field/index temps land in r2/r3/ip (orig). base 022cf180. */
typedef unsigned short u16;
extern char gOv002_Duel_GraveCount[];
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateDimensionDistortion(Ov002Effect *self, Ov002Effect *arg1) {
    if (self->event != 0x23) {
        if (*(int *)(gOv002_Duel_GraveCount + (self->player & 1) * 0x868) != 0) return 0;
    }
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
