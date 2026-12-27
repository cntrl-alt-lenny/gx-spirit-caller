#include "game/ov002_areas.h"

extern int Ov002_MoveSlotsByEffect(void *self, unsigned int mask, int kind, int flags);

typedef struct {
    unsigned short a;
    unsigned short b0 : 1;
    unsigned short rest : 15;
    unsigned int w[5];
} Req;

int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v) {
    Req r = {0};
    unsigned int mask = 1 << (slot + p * 16);
    r.a = v;
    r.b0 = p ^ q;
    return (Ov002_MoveSlotsByEffect(&r, mask, GRAVE, 0) & mask) != 0;
}
