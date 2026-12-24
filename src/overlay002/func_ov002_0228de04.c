/* func_ov002_0228de04: signed distance of Ov002_GetSlotAttack from 2000 —
 * 2000-r when arg0 is the active player, else r-2000; arg1 passed through. */
#include "ov002_core.h"
extern int Ov002_GetSlotAttack(int a, int b);
int func_ov002_0228de04(int arg0, int arg1) {
    if (arg0 == *(int *)(data_ov002_022d016c + 3308))
        return 2000 - Ov002_GetSlotAttack(arg0, arg1);
    return Ov002_GetSlotAttack(arg0, arg1) - 2000;
}
