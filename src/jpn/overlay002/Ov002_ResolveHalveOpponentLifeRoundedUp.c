#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char gOv002_Duel[];
extern void Ov002_QueueSetLifePoints(int player, int lifePoints);
int Ov002_ResolveHalveOpponentLifeRoundedUp(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel + ((1 - self->player) & 1) * 0x868);
    Ov002_QueueSetLifePoints(1 - self->player, (v + 1) >> 1);
    return 0;
}
