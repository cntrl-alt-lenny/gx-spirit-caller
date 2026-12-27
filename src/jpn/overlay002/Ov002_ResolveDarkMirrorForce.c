/* Ov002_ResolveDarkMirrorForce: unless arg0's bit2 (of +4) is set, resolve its target
 * (Ov002_GetFittingSlots) and apply Ov002_RemoveSlotsFromPlay; return 0. */
#include "ov002_core.h"
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(void *a, int b, int c);
int Ov002_ResolveDarkMirrorForce(void *arg0) {
    int r;
    if ((unsigned)(*(u16 *)((char *)arg0 + 4) << 29) >> 31) return 0;
    r = Ov002_GetFittingSlots(arg0);
    Ov002_RemoveSlotsFromPlay(arg0, r, 0);
    return 0;
}
