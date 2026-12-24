/* Ov002_QueueCommand receives command 55 with arg1 and arg3 packed together.
 * The fourth halfword includes the 0x100 flag. */
#include "ov002_core.h"
extern int func_ov002_021b4054(int a, int, int, int);
void Ov002_QueueRemoveSlotEffectByKind(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int r = func_ov002_021b4054(arg0, arg1, arg2, arg3);
    if (r == 0) return;
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 55),
                               (u16)((u8)arg1 | ((u8)arg3 << 8)),
                               (u16)arg2, (u16)((u8)arg4 | 0x100));
}
