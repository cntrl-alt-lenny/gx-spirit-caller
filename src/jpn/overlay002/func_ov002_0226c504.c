#include "../game/ov002_duel.h"

extern int Ov002_CanChangeControl(u32 a, u32 b, u32 c);
extern int Ov002_IsUnaffectedBySpell(u32 a, u32 b, u32 c);

int func_ov002_0226c504(u32 a, int b, int c)
{
    int i = b + c;
    if (a != data_ov002_022cf08c.requestPlayer) return 0;
    if (i > 4) return 0;
    if (data_ov002_022cf08c.players[a & 1].slots[i].card.id == 0) return 0;
    if (Ov002_CanChangeControl(a, i, 0x142a) == 0) return 0;
    if (Ov002_IsUnaffectedBySpell(a, i, a != data_ov002_022cf08c.requestValues[1]) != 0) return 0;
    return 0x800;
}
