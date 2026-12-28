#include "game/ov002_effect.h"

/* Ov002_CanActivateListSummonWithFlag16Clear: C-39f bit-0-indexed table lookup (gotcha 14).
 * 3-arg/2-arg helper keeps self+arg1 live -> index to ip/r2/r3;
 * explicit (bit0 & 1) reproduces the redundant `and #1`.
 */
typedef unsigned short u16;
extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateListSummonWithFlag16Clear(Ov002Effect *self, Ov002Effect *arg1) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_PlayerFlags + (self->player & 1) * 0x868);
    if ((v >> 16) & 1) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
