#include "../game/ov002_chain.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);

int Ov002_ResolveAddCountersToFittingSlots(Ov002Effect *effect) {
    int k;
    int j;
    int i;
    for (i = 0; i < 2; i++) {
        k = gOv002_Duel.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(effect, k, j) != 0) {
                Ov002_QueueChangeCappedCounters(k, j, 1);
            }
        }
    }
    return 0;
}
