#include "game/ov002_effect.h"

/* Ov002_CanActivateCemetaryBomb: C-39f (1-bit0)-indexed 0x868-table -> v != 0. */
typedef unsigned short u16;
extern char gOv002_Duel_GraveCount[];
int Ov002_CanActivateCemetaryBomb(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel_GraveCount + ((1 - self->player) & 1) * 0x868);
    return v != 0;
}
