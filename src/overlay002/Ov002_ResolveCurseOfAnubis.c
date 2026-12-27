#include "ov002_core.h"

extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern int func_ov002_021d5a08(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);

int Ov002_ResolveCurseOfAnubis(struct Ov002Self *self) {
    int tag, j, i;

    func_ov002_021e2b3c();

    for (i = 0; i < 2; i++) {
        tag = D016C->f_cec ^ i;
        for (j = 0; j < 5; j++) {
            if (Ov002_EffectStillFitsSlot((int)self, tag, j) != 0) {
                Ov002_TryChangePosition(self, tag, j, 0, 0);
                func_ov002_021d5a08(self, tag, j, self->f0, 2, 0);
            }
        }
    }

    func_ov002_021e2c5c();
    return 0;
}
