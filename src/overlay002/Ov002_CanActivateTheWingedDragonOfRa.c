#include "game/ov002_effect.h"

/* Ov002_CanActivateTheWingedDragonOfRa: C-39f bit0-indexed 0x868-table -> v > 1 ? 2 : 1. */
typedef unsigned short u16;
extern char gOv002_Duel[];
int Ov002_CanActivateTheWingedDragonOfRa(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel + (self->player & 1) * 0x868);
    return v > 1 ? 2 : 1;
}
