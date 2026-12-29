#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* The start of an Ov002Effect, cleared by words. */
typedef struct {
    u16 a;
    u16 flag : 1;
    u16 rest : 15;
    u32 pad[5];
} Req;

int Ov002_ReturnSlotToHandByCardId(int player, int slot, int opposingEffect, u16 cardId) {
    Req r = {0};
    u32 mask = 1 << (slot + player * 16);
    r.a = cardId;
    r.flag = (u16)(player ^ opposingEffect);
    return (Ov002_MoveSlotsByEffect((Ov002Effect *)&r, mask, HAND, 0) & mask) != 0;
}
