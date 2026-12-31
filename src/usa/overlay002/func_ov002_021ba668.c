#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"
#include "../game/card_stats.h"

s32 Ov002_CountInExtraDeck(s32 side, s32 id)
{
    u32 i;
    s32 n;
    Ov002CardWord *p;
    Ov002Player *s;

    n = 0;
    i = n;
    if (i < gOv002_Duel.players[side & 1].extraCount) {
        s = &gOv002_Duel.players[side & 1];
        p = s->extra;
        do {
            if (Card_HasSameName(p->id, id) != 0) {
                n++;
            }
            i++;
            p++;
        } while (i < s->extraCount);
    }
    return n;
}
