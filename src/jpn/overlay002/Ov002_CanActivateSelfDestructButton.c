#include "../game/ov002_duel.h"

int Ov002_CanActivateSelfDestructButton(void *p)
{
    u16 v = *(u16 *)((char *)p + 2);
    unsigned int bit = (unsigned)(v << 31) >> 31;
    int i = bit & 1;
    int j = (1 - bit) & 1;
    if (data_ov002_022cf08c.players[i].lifePoints + 0x1b58 <= data_ov002_022cf08c.players[j].lifePoints)
        return 1;
    return 0;
}
