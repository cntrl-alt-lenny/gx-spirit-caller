/* Ov002_CanActivateMacroCosmos: 2 when busy (Ov002_CanActivateSummonWithZoneAndDeckOrList), else 1 iff the 2-bit
 * state field (bits 12..13 of +2) is 0. */
#include "ov002_core.h"
extern int Ov002_CanActivateSummonWithZoneAndDeckOrList(void *effect, int context);
int Ov002_CanActivateMacroCosmos(void *arg0, int arg1) {
    if (Ov002_CanActivateSummonWithZoneAndDeckOrList(arg0, arg1) != 0) return 2;
    return ((unsigned)(*(u16 *)((char *)arg0 + 2) << 18) >> 30) == 0;
}
