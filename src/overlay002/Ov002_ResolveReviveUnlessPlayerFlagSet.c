#include "game/ov002_effect.h"

/* Ov002_ResolveReviveUnlessPlayerFlagSet: C-39f bit-0-indexed table lookup (gotcha 14).
 * 3-arg/2-arg helper keeps self+arg1 live -> index to ip/r2/r3;
 * explicit (bit0 & 1) reproduces the redundant `and #1`.
 */
typedef unsigned short u16;
extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveReviveUnlessPlayerFlagSet(Ov002Effect *self, Ov002Effect *arg1) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_PlayerFlags + (self->player & 1) * 0x868);
    if ((v >> 16) & 1) return 0;
    Ov002_ResolveReviveGraveTarget(self, arg1);
    return 0;
}
