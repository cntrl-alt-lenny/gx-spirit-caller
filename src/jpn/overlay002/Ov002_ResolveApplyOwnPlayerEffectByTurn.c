#include "game/card_ids.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_resolve.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveApplyOwnPlayerEffectByTurn(Ov002Effect *p, Ov002Effect *unused1)
{
    u32 h = p->id;
    u32 v;    /* not set for any other id */

    switch (h) {
    case SOLOMON_S_LAWBOOK:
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
        Ov002_QueueAddPlayerEffect(p->player, h, (u16)((t << 4) | 1), p->copy);
    }
    return 0;
}
