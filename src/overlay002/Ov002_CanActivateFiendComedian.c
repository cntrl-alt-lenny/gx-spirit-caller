#include "game/ov002_effect.h"

/* Ov002_CanActivateFiendComedian: C-39f self-consumed variant — helper(bit0,
 * 1-bit0, table[1-bit0]) != 0. */
typedef unsigned short u16;
extern char gOv002_Duel_GraveCount[];
extern int Ov002_CanRemoveFromGrave(int player, int gravePlayer);
int Ov002_CanActivateFiendComedian(Ov002Effect *self) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_GraveCount + ((1 - self->player) & 1) * 0x868);
    if (v == 0) return 0;
    return Ov002_CanRemoveFromGrave(self->player, 1 - self->player) != 0;
}
