#include "ov002_core.h"

struct Ov002_022933c4_Low13 {
    unsigned int low13 : 13;
};

extern int func_ov002_022806a4(int a, int b, int c);
extern int *Ov002_GetChosenListCard(void);
extern int Card_GetDefence(int v);

int Ov002_AiUsesSilentFiend(struct Ov002Self *self)
{
    struct Ov002_022933c4_Low13 *p;
    int r;

    if (func_ov002_022806a4(self->b0, self->f0, 0) < 0)
        goto ret0;
    p = (struct Ov002_022933c4_Low13 *)Ov002_GetChosenListCard();
    r = p->low13;
    if (Card_GetDefence(r) > 0x708)
        return 1;
ret0:
    return 0;
}
