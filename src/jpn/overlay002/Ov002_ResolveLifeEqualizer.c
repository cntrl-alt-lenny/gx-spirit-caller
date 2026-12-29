#include "../game/ov002_effect.h"
#include "../game/ov002_queue.h"

/* Ov002_ResolveLifeEqualizer: D1 with pool literal arg.
 *
 *     bl helper(bit0, 3000); re-read; bl helper(!bit0, 3000); return 0
 *
 * Pool literal 0x00000bb8 = 3000.
 */

int Ov002_ResolveLifeEqualizer(Ov002Effect *self) {
    Ov002_QueueSetLifePoints(self->player, 3000);
    Ov002_QueueSetLifePoints(1 - self->player, 3000);
    return 0;
}
