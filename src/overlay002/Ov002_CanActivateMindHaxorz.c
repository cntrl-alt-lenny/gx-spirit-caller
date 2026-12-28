#include "game/ov002_effect.h"

/* Ov002_CanActivateMindHaxorz: C-39f (1-bit0)-indexed 0x868-table -> v != 0 ? 2 : 1. */
typedef unsigned short u16;
extern char gOv002_HandCounts[];
int Ov002_CanActivateMindHaxorz(Ov002Effect *self) {
    int v = *(int *)(gOv002_HandCounts + ((1 - self->player) & 1) * 0x868);
    return v != 0 ? 2 : 1;
}
