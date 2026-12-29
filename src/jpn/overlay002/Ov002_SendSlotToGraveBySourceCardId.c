#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

int Ov002_SendSlotToGraveBySourceCardId(int player, int slot, int opposingEffect,
    unsigned short sourceCardId) {
    Ov002Effect r = {0};
    u32 mask = 1 << (slot + player * 16);
    r.id = sourceCardId;
    r.player = player ^ opposingEffect;
    return (Ov002_MoveSlotsByEffect(&r, mask, GRAVE, 0) & mask) != 0;
}
