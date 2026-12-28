/* Ov002_ResolveSwordsOfConcealingLight: nested loop (i in 0..1, j in 0..10), gating
 * Ov002_TrySetFaceDownDefence(self, D016C->f_cec^i, j) on Ov002_EffectStillFitsSlot.
 * Ov002_BeginEventGroup/021e2b6c bracket the whole scan. */
#include "ov002_core.h"

extern void Ov002_TrySetFaceDownDefence(struct Ov002Effect *effect, int player, int slot);
extern int Ov002_EffectStillFitsSlot(struct Ov002Effect *effect, int player, int slot);

int Ov002_ResolveSwordsOfConcealingLight(struct Ov002Effect *self) {
    int i;

    Ov002_BeginEventGroup();

    for (i = 0; i < 2; i++) {
        int xorval = D016C->f_cec ^ i;
        int j;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(self, xorval, j) != 0) {
                Ov002_TrySetFaceDownDefence(self, xorval, j);
            }
        }
    }

    Ov002_EndEventGroup();
    return 0;
}
