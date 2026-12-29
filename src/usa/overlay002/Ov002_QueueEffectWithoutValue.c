#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"

void Ov002_QueueEffectWithoutValue(int trigger, int copy) {
    Ov002_QueuePackedEffect(QUEUE_PENDING, trigger, copy, 0);
}
