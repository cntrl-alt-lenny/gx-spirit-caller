#include "../game/ov002_effect.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

unsigned int Ov002_DestroySlotsBySourceCardId(int player, int sourceCardId, int mask) {
    Ov002Effect s = {0};
    s.id = (unsigned short)sourceCardId;
    s.player = (unsigned short)player;
    return Ov002_MoveSlotsByEffect(&s, mask, GRAVE, 2);
}
