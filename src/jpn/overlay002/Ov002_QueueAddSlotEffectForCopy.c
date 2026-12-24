/* Ov002_QueueCommand gets the flag from bit 0 of arg0 and the next low byte from bits 1 to 8. */
#include "ov002_core.h"
void Ov002_QueueAddSlotEffectForCopy(int arg0, int arg1, int arg2, u16 arg3) {
    Ov002_QueueCommand((u16)(((arg0 & 1) ? 0x8000 : 0) | 54),
                               (u16)((u8)(arg0 >> 1) | ((u8)arg2 << 8)),
                               (u16)(arg1 | 0x8000), arg3);
}
