/* Ov002_ChooseFieldTargetAfterThreeEffects: classify arg0 (Ov002_CountCopyEffects) — 1 when its result is
 * below 3, else delegate to Ov002_ChooseFieldTarget. */
#include "ov002_core.h"
extern int Ov002_CountCopyEffects(int copy, int effectId);
extern int Ov002_ChooseFieldTarget(void *effect, int previous);
int Ov002_ChooseFieldTargetAfterThreeEffects(void *arg0, int arg1, int arg2) {
    int r = Ov002_CountCopyEffects((unsigned)(*(u16 *)((char *)arg0 + 4) << 17) >> 23, *(u16 *)arg0);
    if (r < 3) return 1;
    return Ov002_ChooseFieldTarget(arg0, arg1);
}
