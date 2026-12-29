#include "../game/ov002_chain.h"
#include "../game/ov002_queue.h"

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
