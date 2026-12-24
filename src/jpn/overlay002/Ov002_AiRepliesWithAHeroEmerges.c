#include "../game/ov002_duel.h"

typedef struct {
    unsigned short pad;
    unsigned short flag : 1;
} S;

extern unsigned int Ov002_CountMonstersInHand(unsigned int a);

int Ov002_AiRepliesWithAHeroEmerges(S *p)
{
    unsigned int n = Ov002_CountMonstersInHand(p->flag);
    return data_ov002_022cf08c.players[p->flag & 1].handCount <= n * 2;
}
