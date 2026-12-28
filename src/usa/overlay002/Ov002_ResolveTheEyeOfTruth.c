#include "../game/ov002_effect.h"

/* Ov002_ResolveTheEyeOfTruth: 2-helper sequence; return 0.
 *
 *   helper1(1-bit0, 1); helper2(60); return 0
 */

extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueWait(int threshold);

int Ov002_ResolveTheEyeOfTruth(Ov002Effect *self) {
    Ov002_QueueSetHandOpen(1 - self->player, 1);
    Ov002_QueueWait(60);
    return 0;
}
