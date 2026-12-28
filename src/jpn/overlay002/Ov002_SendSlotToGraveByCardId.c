#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* The start of an Ov002Effect, cleared by words. */
typedef struct {
    u16 a;
    u16 b0 : 1;
    u16 rest : 15;
    u32 w[5];
} Req;

int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v) {
    Req r = {0};
    u32 mask = 1 << (slot + p * 16);
    r.a = v;
    r.b0 = p ^ q;
    return (Ov002_MoveSlotsByEffect((Ov002Effect *)&r, mask, GRAVE, 0) & mask) != 0;
}
