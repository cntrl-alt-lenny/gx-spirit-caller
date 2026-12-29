#include "../game/ov002_effect.h"
#include "../game/ov002_slot_effects.h"

/* Ov002_ResolveTimidity: clone of Ov002_ResolveColdWave.
 */

int Ov002_ResolveTimidity(Ov002Effect *p) {
    Ov002_QueueAddPlayerEffect(0, p->id, 0x11, 0);
    return 0;
}
