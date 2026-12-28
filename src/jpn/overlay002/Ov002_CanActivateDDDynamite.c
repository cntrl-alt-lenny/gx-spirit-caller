#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_Duel_RemovedCounts[];
int Ov002_CanActivateDDDynamite(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel_RemovedCounts + ((1 - self->player) & 1) * 0x868);
    return v != 0;
}
