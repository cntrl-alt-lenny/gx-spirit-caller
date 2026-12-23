#include "../game/ov002_duel.h"

extern s32 func_0202e2a4(u32 id);

s32 func_ov002_021bbf9c(u32 side)
{
    Ov002Player *s = &data_ov002_022cf08c.players[side & 1];
    s32 i;
    s32 count;
    i = count = 0;
    Ov002Slot *p = s->slots;

    do {
        s32 r = func_0202e2a4(p->card.id);
        i++;
        if (r != 0) {
            count++;
        }
        p++;
    } while (i <= 10);
    return count;
}
