/* Ov002_QueueCommand receives command 55 with the flag in bit 15.
 * Bit 0 of arg0 supplies the flag and bits 1 to 8 supply the next low byte. */
#include "ov002_core.h"
extern int func_ov002_021b4204(int a, int);
void Ov002_QueueRemoveSlotEffectForCopy(int arg0, int arg1, int arg2) {
    int r = func_ov002_021b4204(arg0, arg1);
    if (r == 0) return;
    Ov002_QueueCommand((u16)(((arg0 & 1) ? 0x8000 : 0) | 55),
                               (u16)((u8)(arg0 >> 1) | 0x100),
                               (u16)(arg1 | 0x8000), (u16)arg2);
}
