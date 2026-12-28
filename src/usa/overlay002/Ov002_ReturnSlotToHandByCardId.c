#include "../game/ov002_chain.h"

/* The start of an Ov002Effect, cleared by words. */
typedef struct {
    u16 a;
    u16 flag : 1;
    u16 rest : 15;
    u32 pad[5];
} Req;

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

int Ov002_ReturnSlotToHandByCardId(int p, int slot, int q, u16 val) {
    Req r = {0};
    u32 mask = 1 << (slot + p * 16);
    r.a = val;
    r.flag = (u16)(p ^ q);
    return (Ov002_MoveSlotsByEffect((Ov002Effect *)&r, mask, HAND, 0) & mask) != 0;
}
