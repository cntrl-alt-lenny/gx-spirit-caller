#include "../game/ov002_effects.h"
#include "../game/ov002_queue.h"

/* Pass the packed slot to Ov002_QueueRemoveSlotLinkBySource for both players and all 11 slots. */

void Ov002_QueueRemoveFieldLinksFromSlot(int lo, int hi)
{
    int i, j;
    unsigned short packed = (unsigned short)(((unsigned char)lo) |
                                              (((unsigned char)hi) << 8));
    for (i = 0; i < 2; i++)
        for (j = 0; j <= 10; j++)
            Ov002_QueueRemoveSlotLinkBySource(i, j, packed, 1);
}
