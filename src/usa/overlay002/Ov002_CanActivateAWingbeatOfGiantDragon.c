/* Ov002_CanActivateAWingbeatOfGiantDragon: probe arg0 with its +10 flag set then cleared
 * (Ov002_CountFittingSlots) — 0 if the set-probe fails, else 2/0 on the clear-probe. */
#include "ov002_core.h"
extern int Ov002_CountFittingSlots(void *effect);
int Ov002_CanActivateAWingbeatOfGiantDragon(void *arg0) {
    *(u16 *)((char *)arg0 + 10) = 1;
    if (Ov002_CountFittingSlots(arg0) == 0) return 0;
    *(u16 *)((char *)arg0 + 10) = 0;
    return Ov002_CountFittingSlots(arg0) != 0 ? 2 : 0;
}
