/* Ov002_CanActivateAgainstHighDefence: 0 unless active (Ov002_CanActivateAgainstFaceUpDefender); then 1 iff the
 * scored metric (Ov002_GetSlotDefense of cd314+4/+32) reaches 2000. */
#include "ov002_core.h"
extern int Ov002_CanActivateAgainstFaceUpDefender(void);
extern int Ov002_GetSlotDefense(int a, int b);
int Ov002_CanActivateAgainstHighDefence(void) {
    if (Ov002_CanActivateAgainstFaceUpDefender() == 0) return 0;
    return Ov002_GetSlotDefense(*(int *)(gOv002_Battle + 4), *(int *)(gOv002_Battle + 32)) >= 2000;
}
