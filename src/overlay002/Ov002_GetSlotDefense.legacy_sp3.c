#include "game/ov002_core.h"

extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);

int Ov002_GetSlotDefense(int player, int slot) {
    Ov002CardStats stats;
    Ov002_ComputeCardStats(player, slot, &stats);
    return stats.defense;
}
