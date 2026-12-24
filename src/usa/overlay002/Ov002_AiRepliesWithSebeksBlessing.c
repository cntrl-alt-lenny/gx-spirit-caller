#include "../game/ov002_duel.h"

struct Card {
    unsigned short pad0;
    unsigned short player : 1;
    unsigned short rest : 15;
    char pad4[0x10];
    unsigned int value : 16;
    unsigned int rest14 : 16;
};

extern int func_ov002_0227d9a8(int arg0);
int Ov002_AiRepliesWithSebeksBlessing(struct Card *p)
{
    if (func_ov002_0227d9a8(p->player) >= 2) return 1;
    if (data_ov002_022cf08c.players[p->player & 1].lifePoints <= 1000 || p->value >= 0x5dc) return 1;
    return 0;
}
