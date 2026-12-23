#include "../game/ov002_duel.h"

extern s32 func_0202df24(s32 a, s32 b);

s32 func_ov002_021ba668(s32 side, s32 id)
{
    u32 i;
    s32 n;
    Ov002CardWord *p;
    Ov002Player *s;

    n = 0;
    i = n;
    if (i < data_ov002_022cf08c.players[side & 1].extraCount) {
        s = &data_ov002_022cf08c.players[side & 1];
        p = s->extra;
        do {
            if (func_0202df24(p->id, id) != 0) {
                n++;
            }
            i++;
            p++;
        } while (i < s->extraCount);
    }
    return n;
}
