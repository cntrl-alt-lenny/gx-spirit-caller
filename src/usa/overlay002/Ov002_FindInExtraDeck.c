#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"

s32 Ov002_FindInExtraDeck(s32 side, s32 copy)
{
    u32 i = 0;

    if (i < gOv002_Duel.players[side & 1].extraCount) {
        Ov002Player *s = &gOv002_Duel.players[side & 1];
        Ov002CardWord *p = s->extra;
        do {
            u32 v = *(u32 *)p;
            u32 hi = (v << 2) >> 24;
            u32 lo = (v << 18) >> 31;
            if (copy == (s32)(hi * 2 + lo)) {
                return i;
            }
            i++;
            p++;
        } while (i < s->extraCount);
    }
    return -1;
}
