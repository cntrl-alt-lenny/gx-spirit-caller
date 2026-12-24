/* The guard result supplies the high byte of the second halfword sent to Ov002_QueueCommand. */
#include "ov002_core.h"
extern int func_ov002_021b3f5c(int a, int, int, int);
void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int arg2, int arg3) {
    int r = func_ov002_021b3f5c(arg0, arg1, arg2, arg3);
    if (r == 0) return;
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 56),
                               (u16)((u8)arg1 | ((u8)r << 8)), 0, 0);
}
