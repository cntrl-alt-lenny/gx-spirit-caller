/* Ov002_QueueCommand receives arg1 and arg2 packed together, then arg3 and arg4 unchanged. */
#include "ov002_core.h"
void Ov002_QueueUpdateEffectNode(int arg0, int arg1, int arg2, u16 arg3, u16 arg4) {
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 56),
                               (u16)((u8)arg1 | ((u8)arg2 << 8)), arg3, arg4);
}
