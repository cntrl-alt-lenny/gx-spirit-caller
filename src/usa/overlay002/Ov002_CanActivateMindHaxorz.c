#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_HandCounts[];
int Ov002_CanActivateMindHaxorz(Ov002Effect *self) {
    int v = *(int *)(gOv002_HandCounts + ((1 - self->player) & 1) * 0x868);
    return v != 0 ? 2 : 1;
}
