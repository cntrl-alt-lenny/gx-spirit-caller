/* Pack seven arguments into the three halfwords after command 65 in Ov002_QueueCommand. */
#include "ov002_core.h"
void Ov002_QueueMoveCopyToSlot(int arg0, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6) {
    Ov002_QueueCommand(65,
        (u16)((arg0 & 1) | ((unsigned)(arg1 << 27) >> 26) | ((unsigned)(arg2 << 22) >> 16)),
        (u16)((arg3 & 1) | ((unsigned)(arg4 << 27) >> 26)),
        (u16)((u8)arg5 | ((u8)arg6 << 8)));
}
