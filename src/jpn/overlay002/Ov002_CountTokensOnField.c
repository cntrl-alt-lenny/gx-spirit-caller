#include "../game/ov002_duel.h"
#include "../game/ov002_field_counts.h"

extern s32 Card_IsToken(int id);

s32 Ov002_CountTokensOnField(u32 side)
{
    Ov002Player *s = &gOv002_Duel.players[side & 1];
    s32 i;
    s32 count;
    i = count = 0;
    Ov002Slot *p = s->slots;

    do {
        s32 r = Card_IsToken(p->card.id);
        i++;
        if (r != 0) {
            count++;
        }
        p++;
    } while (i <= 10);
    return count;
}
