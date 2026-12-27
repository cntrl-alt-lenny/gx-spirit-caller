/* Ov002_CanActivateByCopyEffectCount: classify arg0 via Ov002_CountCopyEffects (9-bit kind of +4,
 * the u16 at +0, the u16 at +4) — 2 when the result is <3, else 1. */
#include "ov002_core.h"
extern int Ov002_CountCopyEffects(int copy, int effectId);
int Ov002_CanActivateByCopyEffectCount(void *arg0) {
    int r = Ov002_CountCopyEffects((unsigned)(*(u16 *)((char *)arg0 + 4) << 17) >> 23, *(u16 *)arg0);
    return r < 3 ? 2 : 1;
}
