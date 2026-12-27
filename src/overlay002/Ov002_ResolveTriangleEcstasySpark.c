/* Ov002_ResolveTriangleEcstasySpark: nested loop outer=0..1, inner=0..4; if
 * Ov002_EffectStillFitsSlot(self,outer,inner), forward to
 * func_ov002_021d5a08(self,outer,inner,self->f0,2,0). Afterward, always
 * notify Ov002_AddPlayerEffect(self->b0, self->f0, 1, 0). Returns 0. */
#include "ov002_core.h"

extern int Ov002_EffectStillFitsSlot(struct Ov002Self *effect, int player, int slot);
extern int func_ov002_021d5a08(struct Ov002Self *self, int a, int b, u16 c, u16 d, u16 e);
extern void Ov002_AddPlayerEffect(int player, int b, int c, int d);

int Ov002_ResolveTriangleEcstasySpark(struct Ov002Self *self) {
    int outer, inner;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner < 5; inner++) {
            if (Ov002_EffectStillFitsSlot(self, outer, inner) != 0) {
                func_ov002_021d5a08(self, outer, inner, self->f0, 2, 0);
            }
        }
    }
    Ov002_AddPlayerEffect(self->b0, self->f0, 1, 0);
    return 0;
}
