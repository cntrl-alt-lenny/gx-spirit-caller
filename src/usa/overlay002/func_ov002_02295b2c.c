/* func_ov002_02295b2c: guard func_ov002_02291138(self) and
 * Ov002_CanStillEnterBattlePhase(self->b0); double loop outer=0..1, inner=0..4 —
 * if Ov002_EffectFitsSlot(self,outer,inner) and
 * func_ov002_0228dcf4(outer,inner)>=0x1f4, return 1. */
#include "ov002_core.h"

extern int func_ov002_02291138(void *self, int);
extern int Ov002_CanStillEnterBattlePhase(int bit0);
extern int Ov002_EffectFitsSlot(void *self, int outer, int inner);
extern int func_ov002_0228dcf4(int outer, int inner);

int func_ov002_02295b2c(struct Ov002Self *self, int arg1) {
    int outer, inner;

    if (func_ov002_02291138(self, arg1) == 0)
        return 0;
    if (Ov002_CanStillEnterBattlePhase(self->b0) == 0)
        return 0;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner < 5; inner++) {
            if (Ov002_EffectFitsSlot(self, outer, inner) != 0) {
                if (func_ov002_0228dcf4(outer, inner) >= 0x1f4)
                    return 1;
            }
        }
    }
    return 0;
}
