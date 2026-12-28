#include "game/ov002_effect.h"

/* Ov002_CanActivateEnchantingFittingRoom: C-39f bit-0-indexed table lookup (gotcha 14).
 * 3-arg/2-arg helper keeps self+arg1 live -> index to ip/r2/r3;
 * explicit (bit0 & 1) reproduces the redundant `and #1`.
 */
typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateEnchantingFittingRoom(Ov002Effect *self, Ov002Effect *arg1) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + (self->player & 1) * 0x868);
    if (v < 4) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
