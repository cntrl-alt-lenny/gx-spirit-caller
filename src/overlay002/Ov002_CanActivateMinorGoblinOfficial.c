#include "game/ov002_effect.h"

/* Ov002_CanActivateMinorGoblinOfficial: C-39f (1-bit0) 0x868-table, stride-reuse bound 0xbb8. */
typedef unsigned short u16;
extern char gOv002_Duel[];
int Ov002_CanActivateMinorGoblinOfficial(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel + ((1 - self->player) & 1) * 0x868);
    return v <= 0xbb8;
}
