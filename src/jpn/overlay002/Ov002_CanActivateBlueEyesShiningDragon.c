#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int IsValue12D3Or147E(int card);
extern int Card_IsMonster(int id);

int Ov002_CanActivateBlueEyesShiningDragon(Ov002Effect *self, Ov002Effect *arg1) {
    int i;
    int count;

    if (!arg1)
        return 0;

    if (IsValue12D3Or147E(arg1->id) != 0)
        return 0;

    Card_IsMonster(arg1->id);

    i = 0;
    count = arg1->targetCount;
    if (count <= 0)
        goto fail;

    do {
        int result = Ov002_GetTargetSlot(arg1, i);
        unsigned short packed = (unsigned short)((self->player & 0xff) | ((unsigned char)self->slot << 8));
        if (result == packed)
            return 1;
        i++;
    } while (i < arg1->targetCount);

fail:
    return 0;
}
