#include "ov002_core.h"

extern int func_ov002_022576d8(int arg0);
extern int func_ov002_0228c864(int b0, unsigned int mask, int (*callback)(int, int));
extern int Ov002_GetSlotBaseAttack(int a, int b);
extern int func_ov002_0228db8c(int player, int idx);

int Ov002_AiUsesMisfortune(struct Ov002Self *self) {
    int p = func_ov002_022576d8((int)self);
    int opponent = 1 - self->b0;
    int gateResult = func_ov002_0228c864(opponent, p, func_ov002_0228db8c);

    if (gateResult < 0)
        goto fail;

    opponent = 1 - self->b0;
    {
        int result = Ov002_GetSlotBaseAttack(opponent, gateResult);
        int half = result / 2;

        opponent = 1 - self->b0;
        if (*(int *)((char *)data_ov002_022cf16c + (opponent & 1) * 0x868) <= result / 2)
            return 1;
        if (half > 1000)
            return 1;
    }
fail:
    return 0;
}
