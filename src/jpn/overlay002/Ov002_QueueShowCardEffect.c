/* Ov002_QueueShowCardEffect: post a 0x2F event (high bit = arg0), payload arg1,1. */
#include "ov002_core.h"
void Ov002_QueueShowCardEffect(int arg0, int arg1) {
    Ov002_QueueCommand((u16)((arg0 ? 0x8000 : 0) | 0x2F), (u16)arg1, 1, 0);
}
