/* The first five targets are stored on the effect and the rest in the ring.
 * Bits 5 through 13 hold the copy number. */
#include "../game/ov002_effect.h"


int Ov002_GetTargetCopy(Ov002Effect *effect, int index) {
    u16 *p;
    if (index < 5) {
        p = &effect->targets[index];
    } else {
        int n = (effect->targetBase + index - 5) % 128;
        p = &gOv002_ExtraTargets.raw[n];
    }
    return (unsigned)((u16)*p << 18) >> 23;
}
