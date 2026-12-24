/* func_ov002_02207f14: 0 unless active (func_ov002_02208e10); then 1 iff the
 * scored metric (Ov002_GetSlotDefense of cd314+4/+32) reaches 2000. */
#include "ov002_core.h"
extern int func_ov002_02208e10(void);
extern int Ov002_GetSlotDefense(int a, int b);
int func_ov002_02207f14(void) {
    if (func_ov002_02208e10() == 0) return 0;
    return Ov002_GetSlotDefense(*(int *)(gOv002_Battle + 4), *(int *)(gOv002_Battle + 32)) >= 2000;
}
