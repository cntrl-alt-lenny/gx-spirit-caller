/* Ov002_QueueShowHandCard: arg-pack post — kind 81 (+0x8000 when arg0 set). */
#include "ov002_core.h"
void Ov002_QueueShowHandCard(int arg0, int arg1) {
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 81), (u16)arg1, 0, 0);
}
