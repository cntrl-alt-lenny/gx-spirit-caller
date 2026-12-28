#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_Duel[];
int Ov002_CanActivateMinorGoblinOfficial(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel + ((1 - self->player) & 1) * 0x868);
    return v <= 0xbb8;
}
