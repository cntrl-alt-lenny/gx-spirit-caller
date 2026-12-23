#include "game/ov002_duel.h"

extern s32 func_0202e2f8(u32 id);

s32 func_ov002_021bc07c(u32 side)
{
    Ov002Player *s = &data_ov002_022cf16c.players[side & 1];
    s32 i;
    s32 count;
    i = count = 0;
    Ov002Slot *p = s->slots;

    do {
        s32 r = func_0202e2f8(p->card.id);
        i++;
        if (r != 0) {
            count++;
        }
        p++;
    } while (i <= 10);
    return count;
}
