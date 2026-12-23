#include "../game/ov002_duel.h"

s32 func_ov002_021b97e4(s32 side, s32 id)
{
    u32 i = 0;

    if (i < data_ov002_022cf08c.players[side & 1].deckCount) {
        Ov002Player *s = &data_ov002_022cf08c.players[side & 1];
        Ov002CardWord *p = s->deck;
        do {
            u32 v = *(u32 *)p;
            u32 hi = (v << 2) >> 24;
            u32 lo = (v << 18) >> 31;
            if (id == (s32)(hi * 2 + lo)) {
                return i;
            }
            i++;
            p++;
        } while (i < s->deckCount);
    }
    return -1;
}
