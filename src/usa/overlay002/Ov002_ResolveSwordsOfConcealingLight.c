/* Check slots 0 through 10 on both sides, starting with the turn player. */
#include "ov002_core.h"

extern void func_ov002_021d6ba8(void *self, int player, int idx);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);

int Ov002_ResolveSwordsOfConcealingLight(void *self) {
    int i;

    func_ov002_021e2a4c();

    for (i = 0; i < 2; i++) {
        int xorval = D016C->f_cec ^ i;
        int j;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(self, xorval, j) != 0) {
                func_ov002_021d6ba8(self, xorval, j);
            }
        }
    }

    func_ov002_021e2b6c();
    return 0;
}
