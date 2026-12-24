/* Ov002_QueueShowActiveCardEffects: post a 0x30 event — special arg0<0 form (kind 1), else
 * high bit = arg0. */
#include "ov002_core.h"
void Ov002_QueueShowActiveCardEffects(int arg0, int arg1) {
    if (arg0 < 0) {
        Ov002_QueueCommand(0x30, (u16)arg1, 1, 0);
        return;
    }
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 0x30), (u16)arg1, 0, 0);
}
