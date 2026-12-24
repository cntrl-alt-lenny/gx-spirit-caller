#include "ov002_core.h"

extern int Ov002_CountMonsters(int bit0);
extern int func_ov002_022806a4(int bit0, int f0, int c);
extern int *Ov002_GetChosenListCard(void);
extern int Card_IsEffectMonster(int id);

int func_ov002_02295990(struct Ov002Self *self) {
    if (Ov002_CountMonsters(self->b0) < 2)
        return 0;
    if (func_ov002_022806a4(self->b0, self->f0, 0) < 0)
        goto fail;
    {
        int id = ((struct Ov002Slot *)Ov002_GetChosenListCard())->id;
        return Card_IsEffectMonster(id) != 0 && id != self->f0;
    }
fail:
    return 0;
}
