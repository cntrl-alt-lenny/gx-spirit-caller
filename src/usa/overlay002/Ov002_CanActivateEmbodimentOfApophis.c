/* Ov002_CanActivateEmbodimentOfApophis: only when the global phase (d008c+3320) is 2 or 4, run
 * Ov002_CanActivateSummonTrapMonster (arg1 passed through); else 0. */
#include "ov002_core.h"
extern int Ov002_CanActivateSummonTrapMonster(int effect, int b);
int Ov002_CanActivateEmbodimentOfApophis(int arg0, int arg1) {
    int v = *(int *)(data_ov002_022d008c + 3320);
    if (v != 2 && v != 4) return 0;
    return Ov002_CanActivateSummonTrapMonster(arg0, arg1);
}
