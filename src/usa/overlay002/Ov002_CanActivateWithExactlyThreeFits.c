/* Ov002_CanActivateWithExactlyThreeFits: 0 when the slot kind (bits 6..11 of +2) is 35; else 1 iff
 * Ov002_CountFittingSlots returns 3. */
#include "ov002_core.h"
extern int Ov002_CountFittingSlots(void *effect);
int Ov002_CanActivateWithExactlyThreeFits(void *arg0) {
    int k = (unsigned)(*(u16 *)((char *)arg0 + 2) << 20) >> 26;
    if (k == 35) return 0;
    return Ov002_CountFittingSlots(arg0) == 3;
}
