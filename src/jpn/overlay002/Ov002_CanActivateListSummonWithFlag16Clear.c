#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_Duel_PlayerFlags[];
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateListSummonWithFlag16Clear(Ov002Effect *self, Ov002Effect *arg1) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_PlayerFlags + (self->player & 1) * 0x868);
    if ((v >> 16) & 1) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
