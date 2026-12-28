#include "game/ov002_effect.h"

/* Ov002_CanActivateSuccessProbability0: C-39f (1-bit0)-indexed 0x868-table -> v >= 2. */
typedef unsigned short u16;
extern char gOv002_Duel_ExtraCount[];
int Ov002_CanActivateSuccessProbability0(Ov002Effect *self) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_ExtraCount + ((1 - self->player) & 1) * 0x868);
    return v >= 2;
}
