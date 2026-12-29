#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

/* Ov002_ResolveColdWave: clone of Ov002_ResolveReverseTrap with constant 0x11.
 */

int Ov002_ResolveColdWave(Ov002Effect *p) {
    Ov002_QueueAddPlayerEffect(0, p->id, 0x11, 0);
    return 0;
}
