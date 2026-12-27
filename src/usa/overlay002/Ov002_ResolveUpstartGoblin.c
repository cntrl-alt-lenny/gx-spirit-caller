#include "ov002_core.h"

extern int Ov002_DrawCards(int player, int count);
extern void Ov002_QueueGainLifePoints(int side, int amount);

int Ov002_ResolveUpstartGoblin(struct Ov002Self *self)
{
    unsigned short f4 = *(unsigned short *)((char *)self + 4);

    if ((((unsigned)f4 << 29) >> 31) != 0)
        return 0;
    if (Ov002_DrawCards(self->b0, 1) != 0) {
        Ov002_QueueGainLifePoints(1 - self->b0, 0x3e8);
    }
    return 0;
}
