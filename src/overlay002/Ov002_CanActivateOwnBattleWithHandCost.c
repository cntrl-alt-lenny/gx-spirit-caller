#include "ov002_core.h"

/* Ov002_CanActivateOwnBattleWithHandCost: self->sixbit must be 0x12 or 0x13; self->b0 must
 * match data_ov002_022d016c's per-player flag at +0xcec; then either
 * cd3f4 side (f0/f1c or f4/f20) must match (b0, fivebit) -> tail-call
 * Ov002_CanActivateWithListableOtherHandCard(self, arg1) passing the incoming arg1 through;
 * else return 0. */
struct Self02204290 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short fivebit : 5;
    unsigned short sixbit : 6;
    unsigned short _pad : 4;
};

extern char data_ov002_022d016c[];
extern char gOv002_Battle[];
extern int Ov002_CanActivateWithListableOtherHandCard(struct Self02204290 *effect, int arg1);

int Ov002_CanActivateOwnBattleWithHandCost(struct Self02204290 *self, int arg1)
{
    if ((unsigned short)(self->sixbit + 0xffee) > 1)
        goto ret_zero_end;

    if (*(int *)(data_ov002_022d016c + 0xcec) != self->b0)
        return 0;

    if (*(int *)(gOv002_Battle + 0) == self->b0 &&
        *(int *)(gOv002_Battle + 0x1c) == self->fivebit)
        goto do_call;

    if (*(int *)(gOv002_Battle + 4) != self->b0)
        goto ret_zero_mid;

    if (*(int *)(gOv002_Battle + 0x20) == self->fivebit)
        goto do_call;

ret_zero_mid:
    return 0;

do_call:
    return Ov002_CanActivateWithListableOtherHandCard(self, arg1);

ret_zero_end:
    return 0;
}
