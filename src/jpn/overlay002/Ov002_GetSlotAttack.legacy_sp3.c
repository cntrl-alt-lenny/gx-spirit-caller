#include "../game/ov002_core.h"
#include "../game/ov002_slot_stats.h"

int Ov002_GetSlotAttack(int player, int slot) {
    Ov002CardStats stats;
    Ov002_ComputeCardStats(player, slot, &stats);
    return stats.attack;
}
