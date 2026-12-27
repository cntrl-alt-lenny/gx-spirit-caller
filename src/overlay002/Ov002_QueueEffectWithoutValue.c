#include "game/ov002_chain.h"

extern void func_ov002_021e2e80(int mode, int packed, int copy, int value);

void Ov002_QueueEffectWithoutValue(int trigger, int copy) {
    func_ov002_021e2e80(QUEUE_PENDING, trigger, copy, 0);
}
