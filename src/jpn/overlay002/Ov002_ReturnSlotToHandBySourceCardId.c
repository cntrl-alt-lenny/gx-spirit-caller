#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

int Ov002_ReturnSlotToHandBySourceCardId(int player, int slot, int opposingEffect, u16 sourceCardId) {
    Ov002Effect r = {0};
    u32 mask = 1 << (slot + player * 16);
    r.id = sourceCardId;
    r.player = (u16)(player ^ opposingEffect);
    return (Ov002_MoveSlotsByEffect(&r, mask, HAND, 0) & mask) != 0;
}
