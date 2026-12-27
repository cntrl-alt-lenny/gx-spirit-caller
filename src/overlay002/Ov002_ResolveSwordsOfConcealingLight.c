/* Ov002_ResolveSwordsOfConcealingLight: nested loop (i in 0..1, j in 0..10), gating
 * func_ov002_021d6c98(self, D016C->f_cec^i, j) on Ov002_EffectStillFitsSlot.
 * func_ov002_021e2b3c/021e2c5c bracket the whole scan. */
#include "ov002_core.h"

extern void func_ov002_021d6c98(void *self, int player, int idx);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);

int Ov002_ResolveSwordsOfConcealingLight(void *self) {
    int i;

    func_ov002_021e2b3c();

    for (i = 0; i < 2; i++) {
        int xorval = D016C->f_cec ^ i;
        int j;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(self, xorval, j) != 0) {
                func_ov002_021d6c98(self, xorval, j);
            }
        }
    }

    func_ov002_021e2c5c();
    return 0;
}
