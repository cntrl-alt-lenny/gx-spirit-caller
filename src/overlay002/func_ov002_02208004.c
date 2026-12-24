/* func_ov002_02208004: 0 unless active (func_ov002_02208f00); then 1 iff the
 * scored metric (Ov002_GetSlotDefense of cd3f4+4/+32) reaches 2000. */
#include "ov002_core.h"
extern int func_ov002_02208f00(void);
extern int Ov002_GetSlotDefense(int a, int b);
int func_ov002_02208004(void) {
    if (func_ov002_02208f00() == 0) return 0;
    return Ov002_GetSlotDefense(*(int *)(gOv002_Battle + 4), *(int *)(gOv002_Battle + 32)) >= 2000;
}
