#include "../game/ov002_effect.h"

#include "../game/ov002_battle.h"

int Ov002_FitsSlotOwnTargetExceptStoredSlot(Ov002Effect *self, int player, int idx) {
    if (idx >= 5) {
        return 0;
    }
    if (self->player != player) {
        return 0;
    }
    if (Ov002_CanTargetSlot(self, player, idx) == 0) {
        return 0;
    }
    if (gOv002_Battle.other == player && gOv002_Battle.otherSlot == idx) {
        return 0;
    }
    return 1;
}
