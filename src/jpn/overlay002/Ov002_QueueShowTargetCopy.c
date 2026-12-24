/* Ov002_QueueShowTargetCopy: arg-pack post — kind 41 (+0x8000 when arg0 set), three u16
 * payload words. Tail-call. */
#include "ov002_core.h"
void Ov002_QueueShowTargetCopy(int arg0, int arg1, int arg2) {
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 41), (u16)arg1, (u16)arg2, 0);
}
