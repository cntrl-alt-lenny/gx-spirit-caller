/* Ov002_QueueSendCardId: arg-pack post — kind 43 (+0x8000 when arg0 set), tag 1. */
#include "ov002_core.h"
void Ov002_QueueSendCardId(int arg0, int arg1) {
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 43), (u16)arg1, 1, 0);
}
