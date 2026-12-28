#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_ResolveApplyOwnPlayerEffectByTurn(Ov002Effect *p, Ov002Effect *unused1)
{
    u32 h = p->id;
    u32 v;    /* not set for any other id */

    switch (h) {
    case 0x137e:
        if (p->player == gOv002_Duel.turnPlayer) {
            v = (gOv002_Duel.phase >= 1) << 1;
        } else {
            v = 1;
        }
        break;
    case 0x14fd:
        v = (p->player == gOv002_Duel.turnPlayer) + 1;
        break;
    }
    {
        unsigned char t = v & 0xf;
        Ov002_AddPlayerEffect(p->player, h, (u16)((t << 4) | 1), p->copy);
    }
    return 0;
}
