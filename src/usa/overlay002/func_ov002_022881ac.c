#include "../game/ov002_duel.h"

typedef struct {
    unsigned short pad;
    unsigned short flag : 1;
} S;

extern unsigned int func_ov002_021c3afc(unsigned int a);

int func_ov002_022881ac(S *p)
{
    unsigned int n = func_ov002_021c3afc(p->flag);
    return data_ov002_022cf08c.players[p->flag & 1].handCount <= n * 2;
}
