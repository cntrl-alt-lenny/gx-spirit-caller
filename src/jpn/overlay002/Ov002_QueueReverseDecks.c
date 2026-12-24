/* Ov002_QueueCommand receives command 0x59 and the low halfword of arg0. */
#include "ov002_core.h"
void Ov002_QueueReverseDecks(int arg0) {
    Ov002_QueueCommand(0x59, (u16)arg0, 0, 0);
}
