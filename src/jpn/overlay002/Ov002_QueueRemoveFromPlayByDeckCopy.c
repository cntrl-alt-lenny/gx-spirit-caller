/* Ov002_QueueRemoveFromPlayByDeckCopy: arg-pack post — kind 51, tag 13, (u16)arg2, (u16)arg1. */
#include "ov002_core.h"
void Ov002_QueueRemoveFromPlayByDeckCopy(int arg0, int arg1, int arg2) {
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 51), 13, (u16)arg2, (u16)arg1);
}
