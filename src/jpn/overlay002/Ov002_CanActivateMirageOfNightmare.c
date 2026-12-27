#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 side : 1;
    u16 idx : 5;
    u16 rest : 10;
} Arg;

extern int Ov002_SlotHasEffect(u32 player, u32 slot, u32 effectId);

int Ov002_CanActivateMirageOfNightmare(Arg *p)
{
    if (data_ov002_022cf08c.turnPlayer != p->side) {
        return data_ov002_022cf08c.players[p->side & 1].handCount < 4;
    }
    return Ov002_SlotHasEffect(p->side, p->idx, p->a);
}
