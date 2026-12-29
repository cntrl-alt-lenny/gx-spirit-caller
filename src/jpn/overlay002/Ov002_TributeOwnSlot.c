#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

void Ov002_TributeOwnSlot(int player, int slot) {
    Ov002Effect s = {0};
    s.player = player;
    Ov002_TributeSlot(&s, player, slot);
}
