#include "game/ov002_effect.h"

/* Ov002_CanActivateTrapDustshoot: C-39f (1-bit0)-indexed 0x868-table -> v >= 4. */
typedef unsigned short u16;
extern char gOv002_HandCounts[];
int Ov002_CanActivateTrapDustshoot(Ov002Effect *self) {
    unsigned int v = *(unsigned int *)(gOv002_HandCounts + ((1 - self->player) & 1) * 0x868);
    return v >= 4;
}
