/* Ov002_QueueFlipDeckTopDisplay: when the cf17c slot is set, post a 0x58 event (high bit
 * = player), payload 0xD. */
#include "ov002_core.h"
void Ov002_QueueFlipDeckTopDisplay(int player) {
    if (*(int *)((char *)data_ov002_022cf17c + (player & 1) * 0x868) == 0)
        return;
    Ov002_QueueCommand((u16)((player ? 0x8000 : 0) | 0x58), 0xD, 0, 0);
}
