/* Ov002_QueueCommand receives command 0x0a and the low halfword of arg0. */
#include "ov002_core.h"
void Ov002_QueueWait(int arg0) {
    Ov002_QueueCommand(0xa, (u16)arg0, 0, 0);
}
