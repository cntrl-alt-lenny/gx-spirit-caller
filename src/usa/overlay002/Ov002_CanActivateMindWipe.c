#include "../game/ov002_effect.h"

/* Ov002_CanActivateMindWipe: 0 if the opponent's cf098 phase is 0; else 1 iff it is
 * <= 3. */
#include "ov002_core.h"
int Ov002_CanActivateMindWipe(Ov002Effect *arg0) {
    int v = *(int *)(gOv002_HandCounts + ((1 - arg0->player) & 1) * 0x868);
    int r = 0;
    if (v == 0) return r;
    if ((unsigned)v <= 3) r = 1;
    return r;
}
