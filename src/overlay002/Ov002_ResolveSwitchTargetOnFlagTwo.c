/* Ov002_ResolveSwitchTargetOnFlagTwo: only when d016c+208 has bit0 clear and bit1 set, run
 * Ov002_ResolveSwitchTargetByPosition (arg1 passed through); else 0. */
#include "ov002_core.h"
extern int Ov002_ResolveSwitchTargetByPosition(void *self, int b);
int Ov002_ResolveSwitchTargetOnFlagTwo(void *arg0, int arg1) {
    unsigned v = *(int *)(data_ov002_022d016c + 208);
    if (v & 1) return 0;
    if (!((v >> 1) & 1)) return 0;
    return Ov002_ResolveSwitchTargetByPosition(arg0, arg1);
}
