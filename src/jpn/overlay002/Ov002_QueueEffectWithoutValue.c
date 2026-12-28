#include "../game/ov002_chain.h"

extern void Ov002_QueuePackedEffect(int mode, u32 packed, int copy, u32 value);

void Ov002_QueueEffectWithoutValue(int trigger, int copy) {
    Ov002_QueuePackedEffect(QUEUE_PENDING, trigger, copy, 0);
}
