#include "game/ov002_core.h"
#include "game/ov002_slot_stats.h"

/* The Level with the effects that change it, not only the printed one. */
int Ov002_GetSlotLevel(int player, int slot) {
    return Ov002_ComputeSlotLevel(player, slot, 0);
}
