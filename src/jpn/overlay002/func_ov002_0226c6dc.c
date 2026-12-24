#include "../game/ov002_duel.h"

extern int Ov002_IsUnaffectedByTrap(u32 a, u32 b, u32 c);

int func_ov002_0226c6dc(u32 a, int b, int c)
{
    u16 val;
    if (a != data_ov002_022cf08c.requestPlayer) goto fail;
    if (b == 11) return 0x800;
    b = b + c;
    if (b > 10) goto fail;
    if (data_ov002_022cf08c.players[a & 1].slots[b].card.id == 0) return 0;
    val = data_ov002_022cf08c.requestValues[1];
    if (val == (u16)((u8)a | ((u8)b << 8))) return 0;
    if (Ov002_IsUnaffectedByTrap(a, b, a != (val & 0xff)) != 0) return 0;
    return 0x800;
fail:
    return 0;
}
