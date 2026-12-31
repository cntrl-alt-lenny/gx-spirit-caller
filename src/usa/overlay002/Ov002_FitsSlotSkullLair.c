#include "../game/ov002_field.h"
#include "../game/ov002_slot_stats.h"

int Ov002_FitsSlotSkullLair(Ov002Effect *self, int player, int idx) {
    if (idx >= MONSTER_SLOTS) {
        return 0;
    }
    if (SLOT(player, idx).card.id == 0) {
        return 0;
    }
    if (SLOT(player, idx).faceUp != 0) {
        if (self->targets[1] != 0) {
            if (self->targets[1] == Ov002_GetSlotLevel(player, idx)) {
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
