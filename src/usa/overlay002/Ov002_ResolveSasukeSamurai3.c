#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_piles.h"

typedef unsigned short u16;
int Ov002_ResolveSasukeSamurai3(Ov002Effect *self) {
    unsigned int v = gOv002_Duel.players[(1 - self->player) & 1].handCount;
    Ov002_QueueEffectDraw(1 - self->player, 7 - (int)v);
    return 0;
}
