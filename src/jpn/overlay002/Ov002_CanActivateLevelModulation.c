#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_Duel_DeckCount[];
extern int Ov002_CanActivateSpecialSummonFromList(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateLevelModulation(Ov002Effect *self, Ov002Effect *arg1) {
    unsigned int v = *(unsigned int *)(gOv002_Duel_DeckCount + ((1 - self->player) & 1) * 0x868);
    if (v < 2) return 0;
    return Ov002_CanActivateSpecialSummonFromList(self, arg1);
}
