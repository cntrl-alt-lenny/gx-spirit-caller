#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveReverseTrap(Ov002Effect *p) {
    Ov002_QueueAddPlayerEffect(0, p->id, 1, 0);
    return 0;
}
