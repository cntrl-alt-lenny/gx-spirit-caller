#include "ov002_core.h"

extern char gOv002_Duel_PlayerFlags[];

int Ov002_CanActivateColdWave(struct Ov002Self *self)
{
    int bit0;
    int val;

    if (D016C->f_cf8 != 2)
        return 0;
    bit0 = self->b0 & 1;
    val = *(int *)(gOv002_Duel_PlayerFlags + bit0 * 0x868);
    return (((unsigned)val >> 20) & 1) == 0;
}
