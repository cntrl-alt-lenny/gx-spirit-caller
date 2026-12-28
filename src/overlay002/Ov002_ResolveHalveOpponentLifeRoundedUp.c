#include "game/ov002_effect.h"

/* Ov002_ResolveHalveOpponentLifeRoundedUp: C-39f self-consumed — helper(1-bit0, (v+1)>>1); return 0. */
typedef unsigned short u16;
extern char gOv002_Duel[];
extern void Ov002_QueueSetLifePoints(int player, int lifePoints);
int Ov002_ResolveHalveOpponentLifeRoundedUp(Ov002Effect *self) {
    int v = *(int *)(gOv002_Duel + ((1 - self->player) & 1) * 0x868);
    Ov002_QueueSetLifePoints(1 - self->player, (v + 1) >> 1);
    return 0;
}
