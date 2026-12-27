#include "../game/ov002_duel.h"

extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern void func_ov002_021d90f0(int a, int b, int c);

int Ov002_ResolveAddCountersToFittingSlots(int a) {
    int k;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        k = data_ov002_022cf08c.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(a, k, j) != 0) {
                func_ov002_021d90f0(k, j, 1);
            }
        }
    }
    return 0;
}
