#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 side : 1;
    u16 rest : 15;
} Arg;

s32 Ov002_AiUsesBurningLand(Arg *p)
{
    u32 side = p->side;

    if (data_ov002_022cf08c.players[(1 - side) & 1].lifePoints <= 500) {
        return 1;
    }
    return data_ov002_022cf08c.players[side & 1].lifePoints > 0x5dc;
}
